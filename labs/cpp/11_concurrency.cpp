// Lab for 06-cpp/11-concurrency-library.md
// jthread + stop_token, scoped_lock, a bounded blocking queue, a thread pool,
// latch/barrier/semaphore, shared_mutex, call_once, futures, thread_local.
#include <atomic>
#include <barrier>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <functional>
#include <future>
#include <latch>
#include <mutex>
#include <numeric>
#include <optional>
#include <semaphore>
#include <shared_mutex>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

#include "lab.hpp"

using namespace std::chrono_literals;

// ---- bounded blocking queue (MPMC) ---------------------------------------------
template <class T>
class BlockingQueue {
 public:
  explicit BlockingQueue(std::size_t cap) : cap_(cap) {}
  bool push(T v) {                                   // blocks while full; false if closed
    std::unique_lock lk(m_);
    not_full_.wait(lk, [&] { return q_.size() < cap_ || closed_; });
    if (closed_) return false;
    q_.push_back(std::move(v));
    lk.unlock();                                     // notify without holding the lock
    not_empty_.notify_one();
    return true;
  }
  std::optional<T> pop() {                           // blocks while empty; nullopt once closed and drained
    std::unique_lock lk(m_);
    not_empty_.wait(lk, [&] { return !q_.empty() || closed_; });
    if (q_.empty()) return std::nullopt;
    T v = std::move(q_.front());
    q_.pop_front();
    lk.unlock();
    not_full_.notify_one();
    return v;
  }
  void close() {
    { std::lock_guard lk(m_); closed_ = true; }
    not_empty_.notify_all();
    not_full_.notify_all();
  }
 private:
  std::mutex m_;
  std::condition_variable not_empty_, not_full_;
  std::deque<T> q_;
  std::size_t cap_;
  bool closed_ = false;
};

// ---- a minimal thread pool -------------------------------------------------------
class ThreadPool {
 public:
  explicit ThreadPool(unsigned n) : q_(256) {
    for (unsigned i = 0; i < n; ++i)
      workers_.emplace_back([this] { while (auto task = q_.pop()) (*task)(); });
  }
  ~ThreadPool() { q_.close(); }                      // jthreads join after the queue drains
  template <class F>
  auto submit(F f) -> std::future<decltype(f())> {
    auto task = std::make_shared<std::packaged_task<decltype(f())()>>(std::move(f));
    auto fut = task->get_future();
    q_.push([task] { (*task)(); });
    return fut;
  }
 private:
  BlockingQueue<std::function<void()>> q_;
  std::vector<std::jthread> workers_;                // declared last: destroyed (joined) first
};

struct Account { std::mutex m; long balance; };
void transfer(Account& from, Account& to, long amount) {
  std::scoped_lock lk(from.m, to.m);                 // deadlock-free, whatever the argument order
  from.balance -= amount;
  to.balance += amount;
}

thread_local int tl_calls = 0;

int main() {
  lab::section("jthread and cooperative cancellation");
  std::atomic<int> ticks{0};
  bool callback_ran = false;
  {
    std::jthread worker([&](std::stop_token st) {
      std::stop_callback cb(st, [&] { callback_ran = true; });
      while (!st.stop_requested()) { ++ticks; std::this_thread::sleep_for(1ms); }
    });
    std::this_thread::sleep_for(20ms);
  }                                                  // destructor: request_stop() + join()
  CHECK(ticks.load() > 0 && callback_ran);

  lab::section("scoped_lock: no deadlock with opposite lock orders");
  Account a{{}, 1000}, b{{}, 1000};
  {
    std::jthread t1([&] { for (int i = 0; i < 10'000; ++i) transfer(a, b, 1); });
    std::jthread t2([&] { for (int i = 0; i < 10'000; ++i) transfer(b, a, 1); });
  }
  CHECK(a.balance == 1000 && b.balance == 1000);

  lab::section("bounded blocking queue: 2 producers, 2 consumers");
  BlockingQueue<int> q(8);
  std::atomic<long> consumed_sum{0};
  std::atomic<int> consumed{0};
  {
    std::vector<std::jthread> consumers;
    for (int c = 0; c < 2; ++c)
      consumers.emplace_back([&] { while (auto v = q.pop()) { consumed_sum += *v; ++consumed; } });
    {
      std::vector<std::jthread> producers;
      for (int p = 0; p < 2; ++p)
        producers.emplace_back([&, p] { for (int i = 1; i <= 5000; ++i) q.push(p * 100000 + i); });
    }                                                // producers joined
    q.close();                                       // consumers drain and exit
  }
  CHECK(consumed == 10000 && consumed_sum == 2L * 12'502'500 + 5000L * 100000);

  lab::section("thread pool with futures");
  {
    ThreadPool pool(3);
    std::vector<std::future<long>> parts;
    for (int chunk = 0; chunk < 8; ++chunk)
      parts.push_back(pool.submit([chunk] {
        long s = 0;
        for (long i = chunk * 1000L; i < (chunk + 1) * 1000L; ++i) s += i;
        return s;
      }));
    long total = 0;
    for (auto& f : parts) total += f.get();
    CHECK(total == 7999L * 8000 / 2);
    auto failing = pool.submit([]() -> int { throw std::runtime_error("kernel failed"); });
    try { failing.get(); CHECK(false); } catch (const std::runtime_error& e) { CHECK(std::string(e.what()) == "kernel failed"); }
  }

  lab::section("latch, barrier, counting_semaphore");
  std::latch ready(3);
  std::atomic<int> phase_sum{0};
  int phases_completed = 0;
  std::barrier sync(3, [&]() noexcept { ++phases_completed; });   // runs once per phase
  std::counting_semaphore<2> dma_slots(2);                       // at most 2 concurrent "DMAs"
  std::atomic<int> in_flight{0}, max_in_flight{0};
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < 3; ++t)
      ts.emplace_back([&, t] {
        ready.count_down();
        ready.wait();                                // everyone starts together
        for (int phase = 0; phase < 4; ++phase) {
          phase_sum += t;
          sync.arrive_and_wait();                    // nobody starts phase n+1 early
        }
        for (int k = 0; k < 5; ++k) {
          dma_slots.acquire();
          int now = ++in_flight;
          int prev = max_in_flight.load();
          while (now > prev && !max_in_flight.compare_exchange_weak(prev, now)) {}
          std::this_thread::sleep_for(1ms);
          --in_flight;
          dma_slots.release();
        }
      });
  }
  CHECK(phases_completed == 4 && phase_sum == 4 * (0 + 1 + 2));
  CHECK(max_in_flight <= 2);

  lab::section("shared_mutex: many readers, one writer");
  std::shared_mutex rw;
  std::vector<int> table(100, 1);
  std::atomic<long> reads{0};
  {
    std::vector<std::jthread> ts;
    for (int r = 0; r < 3; ++r)
      ts.emplace_back([&] { for (int i = 0; i < 2000; ++i) { std::shared_lock lk(rw); reads += table[i % 100]; } });
    ts.emplace_back([&] { for (int i = 0; i < 200; ++i) { std::unique_lock lk(rw); table[i % 100] = 1; } });
  }
  CHECK(reads == 6000);

  lab::section("call_once and thread_local");
  std::once_flag once;
  std::atomic<int> inits{0};
  {
    std::vector<std::jthread> ts;
    for (int t = 0; t < 4; ++t)
      ts.emplace_back([&] { std::call_once(once, [&] { ++inits; }); ++tl_calls; CHECK(tl_calls == 1); });
  }
  CHECK(inits == 1 && tl_calls == 0);                // main thread's copy untouched

  lab::section("std::async");
  auto fut = std::async(std::launch::async, [] { return 6 * 7; });
  CHECK(fut.get() == 42);

  return lab::finish();
}
