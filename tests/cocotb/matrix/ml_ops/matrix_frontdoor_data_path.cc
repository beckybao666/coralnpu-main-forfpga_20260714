#include <stdint.h>

#include "tests/cocotb/matrix/ml_ops/matrix_frontdoor_encoding.h"

extern "C" {

#define MATRIX_FD_SECTION(name) \
  __attribute__((section(".matrix_frontdoor_data." name), used, aligned(32)))

volatile uint8_t matrix_fd_transport_input[256] MATRIX_FD_SECTION("transport_input") = {0};
volatile uint8_t matrix_fd_transport_output[256] MATRIX_FD_SECTION("transport_output") = {0};
volatile int8_t matrix_fd_lhs[512] MATRIX_FD_SECTION("lhs") = {0};
volatile int8_t matrix_fd_rhs[512] MATRIX_FD_SECTION("rhs") = {0};
volatile uint8_t matrix_fd_compute_output[256] MATRIX_FD_SECTION("compute_output") = {0};
volatile uint32_t matrix_fd_status MATRIX_FD_SECTION("status") = 0;
volatile uint32_t matrix_fd_checksum MATRIX_FD_SECTION("checksum") = 0;

}  // extern "C"

static void FillFrontdoorBuffers() {
  for (int i = 0; i < 256; ++i) {
    matrix_fd_transport_input[i] = static_cast<uint8_t>((i * 13 + 7) & 0xff);
    matrix_fd_transport_output[i] = 0;
    matrix_fd_compute_output[i] = 0;
  }

  for (int i = 0; i < 512; ++i) {
    matrix_fd_lhs[i] = static_cast<int8_t>((0x10 + i * 3) & 0xff);
    matrix_fd_rhs[i] = static_cast<int8_t>((0x30 + i * 5) & 0xff);
  }
}

static uint32_t ComputeTransportChecksum() {
  uint32_t checksum = 0;
  for (int i = 0; i < 256; ++i) {
    checksum = (checksum << 5) ^ (checksum >> 2) ^ matrix_fd_transport_output[i];
  }
  return checksum;
}

static void ProgramMsrfAndPrf() {
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(1, MATRIX_FD_PAGE, 1));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(2, MATRIX_FD_TRANSPORT_IN_OFF, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(3, MATRIX_FD_PAGE, 1));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(4, MATRIX_FD_TRANSPORT_OUT_OFF, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(5, MATRIX_FD_PAGE, 1));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(6, MATRIX_FD_LHS_OFF, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(7, MATRIX_FD_PAGE, 1));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(8, MATRIX_FD_RHS_OFF, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(9, MATRIX_FD_PAGE, 1));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(10, MATRIX_FD_COMPUTE_OUT_OFF, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MLIM(12, 0x000, 0));

  MATRIX_EMIT_WORD(MATRIX_ENCODE_PSET(0, 0x1));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_PSET(1, 0x1));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_PSET(2, 0x1));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_PSET(3, 0x2));
}

static void RunTransportPath() {
  MATRIX_EMIT_WORD(MATRIX_WORD_ZERO_TILES);
  MATRIX_EMIT_WORD(MATRIX_ENCODE_LDR(1, 2));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_STR(3, 4));
}

static void RunComputePath() {
  MATRIX_EMIT_WORD(MATRIX_WORD_ZERO_TILES);
  MATRIX_EMIT_WORD(MATRIX_ENCODE_LD1B(5, 6, 0, 0, 0, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MOVA_T2V_B(0, 0, 0, 0, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_LD1B(7, 8, 0, 0, 0, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_MOVA_T2V_B(1, 0, 0, 0, 0));
  MATRIX_EMIT_WORD(MATRIX_WORD_ZERO_TILES);
  MATRIX_EMIT_WORD(MATRIX_ENCODE_SMOPA(0, 2, 1, 1, 0));
  MATRIX_EMIT_WORD(MATRIX_ENCODE_ST1W(9, 10, 3, 0, 0, 0, 0));
}

extern "C" int main() {
  matrix_fd_status = 0x1000u;
  FillFrontdoorBuffers();

  matrix_fd_status = 0x1100u;
  ProgramMsrfAndPrf();

  matrix_fd_status = 0x1200u;
  RunTransportPath();
  matrix_fd_checksum = ComputeTransportChecksum();

  matrix_fd_status = 0x1300u;
  RunComputePath();

  matrix_fd_status = 0x2000u;
  asm volatile("ebreak\n" ::: "memory");
  return 0;
}
