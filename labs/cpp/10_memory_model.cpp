// Lab for 06-cpp/10-memory-model-and-atomics.md
// Message passing, an SPSC ring buffer, relaxed counters, CAS loops, a spinlock,
// the store-buffering litmus test and false sharing.
#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <new>
#include <optional>
#include <thread>
#include <vector>

#include "lab.hpp"

constexpr std::size_t kLine = 64;  // std::hardware_destructive_interference_size on x86-64

// ---- SPSC ring buffer --------------------------------------------------------
// One producer thread calls push, one consumer thread calls pop. Each index is
// written by exactly one side, so no CAS is needed: release/acquire is enough.
template <class T, std::size_t N>
class SpscRing {
  static_assert((N & (N - 1)) == 0, "N must be a power of two");
 public:
  bool push(const T& v) {
    const std::size_t t = tail_.load(std::memory_order_relaxed);   // only we write tail
    if (t - head_cache_ == N) {                                    // looks full: refresh
      head_cache_ = head_.load(std::memory_order_acquire);         // sync with pop's release
      if (t - head_cache_ == N) return false;
    }
    buf_[t & (N - 1)] = v;                                         // write the slot...
    tail_.store(t + 1, std::memory_order_release);                 // ...then publish it
    return true;
  }
  std::optional<T> pop() {
    const std::size_t h = head_.load(std::memory_order_relaxed);   // only we write head
    if (h == tail_cache_) {                                        // looks empty: refresh
      tail_cache_ = tail_.load(std::memory_order_acquire);         // sync with push's release
      if (h == tail_cache_) return std::nullopt;
    }
    T v = buf_[h & (N - 1)];                                       // read the slot...
    head_.store(h + 1, std::memory_order_release);                 // ...then free it
    return v;
  }
 private:
  alignas(kLine) std::atomic<std::size_t> head_{0};   // written by consumer
  alignas(kLine) std::size_t tail_cache_ = 0;         // consumer's private copy of tail
  alignas(kLine) std::atomic<std::size_t> tail_{0};   // written by producer
  alignas(kLine) std::size_t head_cache_ = 0;         // producer's private copy of head
  alignas(kLine) T buf_[N];
};

// ---- CAS loop: atomic max ----------------------------------------------------
void atomic_max(std::atomic<int>& a, int v) {
  int cur = a.load(std::memory_order_relaxed);
  while (cur < v && !a.compare_exchange_weak(cur, v, std::memory_order_relaxed)) {
    // cur was reloaded by compare_exchange_weak; loop re-checks
  }
}

// ---- test-and-test-and-set spinlock with C++20 wait/notify --------------------
class SpinLock {
  std::atomic<bool> locked_{false};
 public:
  void lock() {
    while (locked_.exchange(true, std::memory_order_acquire)) {     // try to take it
      while (locked_.load(std::memory_order_relaxed)) locked_.wait(true, std::memory_order_relaxed);
    }
  }
  void unlock() { locked_.store(false, std::memory_order_release); locked_.notify_one(); }
};

// ---- store buffering litmus test ----------------------------------------------
// x = 1; r1 = y;   ||   y = 1; r2 = x;     Can r1 == r2 == 0 ?
template <std::memory_order StoreOrder, std::memory_order LoadOrder>
int store_buffering(int rounds) {
  std::atomic<int> x{0}, y{0}, start{0}, done{0};
  int r2 = 0, both_zero = 0;
  std::thread other([&] {
    for (int r = 1; r <= rounds; ++r) {
      while (start.load(std::memory_order_acquire) != r) {}
      y.store(1, StoreOrder);
      r2 = x.load(LoadOrder);
      done.store(r, std::memory_order_release);
    }
  });
  for (int r = 1; r <= rounds; ++r) {
    x.store(0, std::memory_order_relaxed);
    y.store(0, std::memory_order_relaxed);
    start.store(r, std::memory_order_release);
    x.store(1, StoreOrder);
    int r1 = y.load(LoadOrder);
    while (done.load(std::memory_order_acquire) != r) {}
    if (r1 == 0 && r2 == 0) ++both_zero;
  }
  other.join();
  return both_zero;
}

// ---- false sharing -------------------------------------------------------------
struct SameLine { std::atomic<std::uint64_t> a{0}, b{0}; };
struct Padded { alignas(kLine) std::atomic<std::uint64_t> a{0}; alignas(kLine) std::atomic<std::uint64_t> b{0}; };
template <class Counters>
double hammer(int iters) {
  Counters c;
  auto t0 = std::chrono::steady_clock::now();
  std::thread t1([&] { for (int i = 0; i < iters; ++i) c.a.fetch_add(1, std::memory_order_relaxed); });
  std::thread t2([&] { for (int i = 0; i < iters; ++i) c.b.fetch_add(1, std::memory_order_relaxed); });
  t1.join(); t2.join();
  return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
}

int main() {
  lab::section("lock-freedom");
  CHECK(std::atomic<int>::is_always_lock_free && std::atomic<void*>::is_always_lock_free);
  struct Big { char b[64]; };
  std::atomic<Big> big{};
  std::printf("  atomic<64-byte struct> lock-free: %s (uses a lock table)\n", big.is_lock_free() ? "yes" : "no");

  lab::section("message passing with release/acquire");
  for (int trial = 0; trial < 1000; ++trial) {
    int data = 0;
    std::atomic<bool> ready{false};
    std::thread producer([&] { data = 42; ready.store(true, std::memory_order_release); });
    while (!ready.load(std::memory_order_acquire)) {}
    if (data != 42) { CHECK(false); break; }
    producer.join();
  }
  CHECK(true);

  lab::section("SPSC ring buffer: 2M items host → 'device' thread");
  constexpr std::uint64_t kItems = 2'000'000;
  auto ring = std::make_unique<SpscRing<std::uint64_t, 1024>>();
  std::uint64_t sum = 0; bool in_order = true;
  auto t0 = std::chrono::steady_clock::now();
  std::thread consumer([&] {
    std::uint64_t expect = 0;
    while (expect < kItems) {
      if (auto v = ring->pop()) { in_order &= *v == expect; sum += *v; ++expect; }
    }
  });
  for (std::uint64_t i = 0; i < kItems;) if (ring->push(i)) ++i;
  consumer.join();
  double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
  std::printf("  %.1f M items/s\n", kItems / ms / 1000.0);
  CHECK(in_order && sum == kItems * (kItems - 1) / 2);

  lab::section("relaxed counter from 4 threads");
  std::atomic<int> hits{0};
  std::atomic<int> best{0};
  std::vector<std::thread> ts;
  for (int t = 0; t < 4; ++t)
    ts.emplace_back([&, t] { for (int i = 0; i < 100'000; ++i) { hits.fetch_add(1, std::memory_order_relaxed); atomic_max(best, t * 1000 + i % 1000); } });
  for (auto& t : ts) t.join();
  CHECK(hits.load() == 400'000 && best.load() == 3999);

  lab::section("spinlock protecting a plain counter");
  SpinLock lk;
  long plain = 0;
  ts.clear();
  for (int t = 0; t < 4; ++t)
    ts.emplace_back([&] { for (int i = 0; i < 50'000; ++i) { lk.lock(); ++plain; lk.unlock(); } });
  for (auto& t : ts) t.join();
  CHECK(plain == 200'000);

  lab::section("store-buffering litmus test");
  constexpr int kRounds = 100'000;
  int relaxed = store_buffering<std::memory_order_relaxed, std::memory_order_relaxed>(kRounds);
  int acq_rel = store_buffering<std::memory_order_release, std::memory_order_acquire>(kRounds);
  int seq_cst = store_buffering<std::memory_order_seq_cst, std::memory_order_seq_cst>(kRounds);
  std::printf("  r1 == r2 == 0 seen: relaxed %d, release/acquire %d, seq_cst %d (of %d)\n", relaxed, acq_rel, seq_cst, kRounds);
  CHECK(seq_cst == 0);  // forbidden by seq_cst; allowed (and observable on x86) for the others

  lab::section("atomic_ref on plain memory (C++20)");
  std::vector<int> hist(4, 0);
  ts.clear();
  for (int t = 0; t < 4; ++t)
    ts.emplace_back([&] { for (int i = 0; i < 10'000; ++i) std::atomic_ref<int>(hist[i % 4]).fetch_add(1, std::memory_order_relaxed); });
  for (auto& t : ts) t.join();
  CHECK(hist[0] == 10'000 && hist[3] == 10'000);

  lab::section("false sharing");
  constexpr int kIters = 5'000'000;
  double same = hammer<SameLine>(kIters), padded = hammer<Padded>(kIters);
  std::printf("  same cache line: %.1f ms, padded: %.1f ms (%.1fx)\n", same, padded, same / padded);
  CHECK(sizeof(Padded) == 2 * kLine);

  return lab::finish();
}
