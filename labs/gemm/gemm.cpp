// GEMM lab: the repo-wide GEMM thread starts here.
// C = A * B, row-major FP32, square N x N. Canonical CPU size: N = 1024.
//   ./gemm_bench            benchmark naive vs tiled at N = 1024
//   ./gemm_bench 512        benchmark at another size
//   ./gemm_bench --test     correctness check (used by ctest)
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <random>
#include <vector>

using Mat = std::vector<float>;

// Naive i-j-k: inner loop walks B down a column (stride N), so almost no reuse.
void gemm_naive(const Mat& A, const Mat& B, Mat& C, int N) {
  for (int i = 0; i < N; ++i)
    for (int j = 0; j < N; ++j) {
      float acc = 0.f;
      for (int k = 0; k < N; ++k) acc += A[i * N + k] * B[k * N + j];
      C[i * N + j] = acc;
    }
}

// Tiled i-k-j: each T x T block of A, B and C is reused while it sits in cache,
// raising arithmetic intensity from ~0.25 to ~T/4 FLOP/byte.
template <int T>
void gemm_tiled(const Mat& A, const Mat& B, Mat& C, int N) {
  std::fill(C.begin(), C.end(), 0.f);
  for (int ii = 0; ii < N; ii += T)
    for (int kk = 0; kk < N; kk += T)
      for (int jj = 0; jj < N; jj += T)
        for (int i = ii; i < std::min(ii + T, N); ++i)
          for (int k = kk; k < std::min(kk + T, N); ++k) {
            const float a = A[i * N + k];
            for (int j = jj; j < std::min(jj + T, N); ++j) C[i * N + j] += a * B[k * N + j];
          }
}

static Mat random_matrix(int N, unsigned seed) {
  std::mt19937 rng(seed);
  std::uniform_real_distribution<float> d(-1.f, 1.f);
  Mat m(size_t(N) * N);
  for (auto& x : m) x = d(rng);
  return m;
}

// Relative error check: FP32 sums in different orders differ by rounding only.
static bool close(const Mat& x, const Mat& y, int N) {
  for (size_t i = 0; i < x.size(); ++i)
    if (std::fabs(x[i] - y[i]) > 1e-4f * N) return false;
  return true;
}

template <class F>
static double best_seconds(F f, int reps) {
  double best = 1e30;
  for (int r = 0; r < reps; ++r) {
    auto t0 = std::chrono::steady_clock::now();
    f();
    best = std::min(best, std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count());
  }
  return best;
}

int main(int argc, char** argv) {
  const bool test = argc > 1 && std::strcmp(argv[1], "--test") == 0;
  const int N = test ? 197 : (argc > 1 ? std::atoi(argv[1]) : 1024);  // 197: not a multiple of the tile
  Mat A = random_matrix(N, 1), B = random_matrix(N, 2), C0(size_t(N) * N), C1(size_t(N) * N);

  if (test) {
    gemm_naive(A, B, C0, N);
    gemm_tiled<64>(A, B, C1, N);
    const bool ok = close(C0, C1, N);
    std::printf("tiled vs naive at N=%d: %s\n", N, ok ? "PASS" : "FAIL");
    return ok ? 0 : 1;
  }

  const double flops = 2.0 * N * N * N;
  const double tn = best_seconds([&] { gemm_naive(A, B, C0, N); }, 2);
  const double tt = best_seconds([&] { gemm_tiled<64>(A, B, C1, N); }, 3);
  std::printf("N=%d  FLOPs=%.2f G\n", N, flops / 1e9);
  std::printf("naive : %8.2f ms  %7.2f GFLOP/s\n", tn * 1e3, flops / tn / 1e9);
  std::printf("tiled : %8.2f ms  %7.2f GFLOP/s  (T=64, speed-up %.1fx)\n", tt * 1e3, flops / tt / 1e9, tn / tt);
  std::printf("results match: %s\n", close(C0, C1, N) ? "yes" : "NO");
  return 0;
}
