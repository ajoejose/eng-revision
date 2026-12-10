// Lab for 06-cpp/16-coroutines-and-modules.md
// A generator, a lazy task with symmetric transfer, and a custom awaiter resumed by an
// event loop (the shape of an async DMA/kernel-completion API). Counts frame allocations.
#include <coroutine>
#include <cstdlib>
#include <deque>
#include <exception>
#include <new>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "lab.hpp"

static int g_news = 0;
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmismatched-new-delete"
void* operator new(std::size_t n) { ++g_news; if (void* p = std::malloc(n ? n : 1)) return p; throw std::bad_alloc(); }
void operator delete(void* p) noexcept { std::free(p); }
void operator delete(void* p, std::size_t) noexcept { std::free(p); }
#pragma GCC diagnostic pop

// ===== generator<T> ===============================================================
template <class T>
class Generator {
 public:
  struct promise_type {
    T current;
    Generator get_return_object() { return Generator{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }   // lazy: don't run until asked
    std::suspend_always final_suspend() noexcept { return {}; }     // keep the frame for done()
    std::suspend_always yield_value(T v) { current = std::move(v); return {}; }
    void return_void() {}
    void unhandled_exception() { throw; }
  };
  explicit Generator(std::coroutine_handle<promise_type> h) : h_(h) {}
  Generator(Generator&& o) noexcept : h_(std::exchange(o.h_, {})) {}
  ~Generator() { if (h_) h_.destroy(); }                            // frees the frame
  std::optional<T> next() {
    if (!h_ || h_.done()) return std::nullopt;
    h_.resume();
    if (h_.done()) return std::nullopt;
    return h_.promise().current;
  }
 private:
  std::coroutine_handle<promise_type> h_;
};

Generator<int> tile_offsets(int rows, int cols, int tile) {
  for (int r = 0; r < rows; r += tile)
    for (int c = 0; c < cols; c += tile) co_yield r * cols + c;     // state survives between calls
}

Generator<long> fibonacci() {                                       // infinite, but lazy
  long a = 0, b = 1;
  while (true) { co_yield a; a = std::exchange(b, a + b); }
}

// ===== Task<T>: lazy, awaitable, resumes its awaiter by symmetric transfer ==============
template <class T>
class Task {
 public:
  struct promise_type {
    std::optional<T> value;
    std::exception_ptr error;
    std::coroutine_handle<> continuation = std::noop_coroutine();
    Task get_return_object() { return Task{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    struct FinalAwaiter {
      bool await_ready() noexcept { return false; }
      std::coroutine_handle<> await_suspend(std::coroutine_handle<promise_type> h) noexcept {
        return h.promise().continuation;                            // jump straight to the awaiter
      }
      void await_resume() noexcept {}
    };
    FinalAwaiter final_suspend() noexcept { return {}; }
    void return_value(T v) { value = std::move(v); }
    void unhandled_exception() { error = std::current_exception(); }
  };
  explicit Task(std::coroutine_handle<promise_type> h) : h_(h) {}
  Task(Task&& o) noexcept : h_(std::exchange(o.h_, {})) {}
  ~Task() { if (h_) h_.destroy(); }

  bool await_ready() const noexcept { return false; }
  std::coroutine_handle<> await_suspend(std::coroutine_handle<> awaiter) noexcept {
    h_.promise().continuation = awaiter;
    return h_;                                                      // start the child now
  }
  T await_resume() {
    if (h_.promise().error) std::rethrow_exception(h_.promise().error);
    return std::move(*h_.promise().value);
  }
  void start() { h_.resume(); }                                     // for the top-level task
  bool done() const { return h_.done(); }
  T result() { return await_resume(); }
 private:
  std::coroutine_handle<promise_type> h_;
};

// ===== an event loop and a "DMA" awaiter ===================================================
struct EventLoop {
  std::deque<std::coroutine_handle<>> ready;
  void run() { while (!ready.empty()) { auto h = ready.front(); ready.pop_front(); h.resume(); } }
};
struct DmaAwaiter {                         // co_await dma(loop, bytes): completes "later"
  EventLoop& loop;
  int bytes;
  bool await_ready() const noexcept { return bytes == 0; }
  void await_suspend(std::coroutine_handle<> h) { loop.ready.push_back(h); }  // the driver would do this on IRQ
  int await_resume() const noexcept { return bytes; }
};
DmaAwaiter dma(EventLoop& loop, int bytes) { return {loop, bytes}; }

std::vector<std::string> trace;
Task<int> load_tile(EventLoop& loop, int id) {
  trace.push_back("load " + std::to_string(id) + " start");
  int moved = co_await dma(loop, 4096);     // suspends; the loop resumes us
  trace.push_back("load " + std::to_string(id) + " done");
  co_return moved;
}
Task<int> run_layer(EventLoop& loop) {
  int a = co_await load_tile(loop, 0);      // sequential code, asynchronous execution
  int b = co_await load_tile(loop, 1);
  co_return a + b;
}
Task<int> failing() { throw std::runtime_error("bad shape"); co_return 0; }
Task<int> catches() {
  try { co_return co_await failing(); } catch (const std::runtime_error&) { co_return -1; }
}

int main() {
  lab::section("generator: lazy, resumable state");
  std::vector<int> offs;
  {
    int before = g_news;
    auto g = tile_offsets(8, 8, 4);
    int frames = g_news - before;           // the frame is heap-allocated unless the compiler
    std::printf("  frame allocations: %d\n", frames);   // proves it can elide it (HALO: Clang does here)
    CHECK(frames <= 1);
    while (auto o = g.next()) offs.push_back(*o);
  }
  CHECK((offs == std::vector<int>{0, 4, 32, 36}));
  auto fib = fibonacci();
  long f10 = 0;
  for (int i = 0; i <= 10; ++i) f10 = *fib.next();
  CHECK(f10 == 55);

  lab::section("tasks awaiting tasks, resumed by an event loop");
  EventLoop loop;
  auto layer = run_layer(loop);
  layer.start();                            // runs until the first DMA suspends
  CHECK(!layer.done() && trace.size() == 1 && loop.ready.size() == 1);
  loop.run();                               // completions resume the chain
  CHECK(layer.done() && layer.result() == 8192);
  CHECK((trace == std::vector<std::string>{"load 0 start", "load 0 done", "load 1 start", "load 1 done"}));

  lab::section("exceptions propagate through co_await");
  auto t = catches();
  t.start();
  CHECK(t.done() && t.result() == -1);

  return lab::finish();
}
