#include <stdint.h>

#include "tests/cocotb/matrix/ml_ops/matrix_instr_accum_encoding.h"

template <uint32_t word>
static inline void MatrixEmitAccumWordOnly() {
  asm volatile(".word %0\n" :: "i"(word) : "memory");
}

extern "C" void MatrixRunSelectedAccumStepNoEbreak(uint32_t step_id) {
  switch (step_id) {
#define MATRIX_ACCUM_CASE(base, repeat, funct7, zada) \
    case MATRIX_ACCUM_STEP_ID((base), (repeat)): \
      MatrixEmitAccumWordOnly<MATRIX_ACCUM_ENCODE_WORD( \
          (funct7), (zada), MATRIX_ACCUM_PM((base), (repeat)), \
          MATRIX_ACCUM_PN((base), (repeat)), MATRIX_ACCUM_ZN((base), (repeat)), \
          MATRIX_ACCUM_ZM((base), (repeat)))>(); \
      break

#define MATRIX_ACCUM_CASES_FOR_BASE(base, funct7, zada) \
    MATRIX_ACCUM_CASE(base, 0, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 1, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 2, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 3, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 4, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 5, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 6, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 7, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 8, funct7, zada); \
    MATRIX_ACCUM_CASE(base, 9, funct7, zada)

#define MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, repeat, funct7, rv, off3) \
    case MATRIX_ACCUM_STEP_ID((base), (repeat)): \
      MatrixEmitAccumWordOnly<MATRIX_ACCUM_ENCODE_INNER_2V_OFF3( \
          (funct7), (rv), (off3), MATRIX_ACCUM_INNER_ZN_2V((base), (repeat)), \
          MATRIX_ACCUM_INNER_ZM_2V((base), (repeat)))>(); \
      break

#define MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, repeat, funct7, rv, off3) \
    case MATRIX_ACCUM_STEP_ID((base), (repeat)): \
      MatrixEmitAccumWordOnly<MATRIX_ACCUM_ENCODE_INNER_4V_OFF3( \
          (funct7), (rv), (off3), MATRIX_ACCUM_INNER_ZN_4V((base), (repeat)), \
          MATRIX_ACCUM_INNER_ZM_4V((base), (repeat)))>(); \
      break

#define MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, repeat, funct7, rv, off2) \
    case MATRIX_ACCUM_STEP_ID((base), (repeat)): \
      MatrixEmitAccumWordOnly<MATRIX_ACCUM_ENCODE_INNER_2V_OFF2( \
          (funct7), (rv), (off2), MATRIX_ACCUM_INNER_ZN_2V((base), (repeat)), \
          MATRIX_ACCUM_INNER_ZM_2V((base), (repeat)))>(); \
      break

#define MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, repeat, funct7, rv, off2) \
    case MATRIX_ACCUM_STEP_ID((base), (repeat)): \
      MatrixEmitAccumWordOnly<MATRIX_ACCUM_ENCODE_INNER_4V_OFF2( \
          (funct7), (rv), (off2), MATRIX_ACCUM_INNER_ZN_4V((base), (repeat)), \
          MATRIX_ACCUM_INNER_ZM_4V((base), (repeat)))>(); \
      break

#define MATRIX_ACCUM_CASE_INNER_2V_O1(base, repeat, funct7, rv, o1) \
    case MATRIX_ACCUM_STEP_ID((base), (repeat)): \
      MatrixEmitAccumWordOnly<MATRIX_ACCUM_ENCODE_INNER_2V_O1( \
          (funct7), (rv), (o1), MATRIX_ACCUM_INNER_ZN_2V((base), (repeat)), \
          MATRIX_ACCUM_INNER_ZM_2V((base), (repeat)))>(); \
      break

#define MATRIX_ACCUM_CASE_INNER_4V_O1(base, repeat, funct7, rv, o1) \
    case MATRIX_ACCUM_STEP_ID((base), (repeat)): \
      MatrixEmitAccumWordOnly<MATRIX_ACCUM_ENCODE_INNER_4V_O1( \
          (funct7), (rv), (o1), MATRIX_ACCUM_INNER_ZN_4V((base), (repeat)), \
          MATRIX_ACCUM_INNER_ZM_4V((base), (repeat)))>(); \
      break

#define MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF3(base, funct7, rv, off3) \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 0, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 1, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 2, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 3, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 4, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 5, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 6, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 7, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 8, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF3(base, 9, funct7, rv, off3)

#define MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF3(base, funct7, rv, off3) \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 0, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 1, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 2, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 3, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 4, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 5, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 6, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 7, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 8, funct7, rv, off3); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF3(base, 9, funct7, rv, off3)

#define MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF2(base, funct7, rv, off2) \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 0, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 1, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 2, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 3, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 4, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 5, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 6, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 7, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 8, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_2V_OFF2(base, 9, funct7, rv, off2)

#define MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF2(base, funct7, rv, off2) \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 0, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 1, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 2, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 3, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 4, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 5, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 6, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 7, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 8, funct7, rv, off2); \
    MATRIX_ACCUM_CASE_INNER_4V_OFF2(base, 9, funct7, rv, off2)

#define MATRIX_ACCUM_CASES_FOR_INNER_2V_O1(base, funct7, rv, o1) \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 0, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 1, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 2, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 3, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 4, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 5, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 6, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 7, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 8, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_2V_O1(base, 9, funct7, rv, o1)

#define MATRIX_ACCUM_CASES_FOR_INNER_4V_O1(base, funct7, rv, o1) \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 0, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 1, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 2, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 3, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 4, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 5, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 6, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 7, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 8, funct7, rv, o1); \
    MATRIX_ACCUM_CASE_INNER_4V_O1(base, 9, funct7, rv, o1)

    MATRIX_ACCUM_CASES_FOR_BASE(1, 0x0B, 0);
    MATRIX_ACCUM_CASES_FOR_BASE(2, 0x0C, 1);
    MATRIX_ACCUM_CASES_FOR_BASE(3, 0x0D, 2);
    MATRIX_ACCUM_CASES_FOR_BASE(4, 0x0E, 3);
    MATRIX_ACCUM_CASES_FOR_BASE(5, 0x0F, 0);
    MATRIX_ACCUM_CASES_FOR_BASE(6, 0x10, 1);
    MATRIX_ACCUM_CASES_FOR_BASE(7, 0x11, 2);
    MATRIX_ACCUM_CASES_FOR_BASE(8, 0x12, 3);
    MATRIX_ACCUM_CASES_FOR_BASE(9, 0x03, 0);
    MATRIX_ACCUM_CASES_FOR_BASE(10, 0x04, 1);
    MATRIX_ACCUM_CASES_FOR_BASE(11, 0x05, 1);
    MATRIX_ACCUM_CASES_FOR_BASE(12, 0x06, 2);
    MATRIX_ACCUM_CASES_FOR_BASE(13, 0x07, 3);
    MATRIX_ACCUM_CASES_FOR_BASE(14, 0x08, 0);
    MATRIX_ACCUM_CASES_FOR_BASE(15, 0x09, 1);
    MATRIX_ACCUM_CASES_FOR_BASE(16, 0x0A, 2);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF3(17, 0x1D, 0, 1);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF3(18, 0x1E, 1, 2);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF3(19, 0x1F, 2, 3);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF3(20, 0x20, 3, 4);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF3(21, 0x21, 0, 5);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF3(22, 0x22, 1, 6);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF2(23, 0x23, 2, 1);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF2(24, 0x24, 3, 2);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF3(25, 0x25, 0, 7);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF3(26, 0x26, 1, 0);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF3(27, 0x27, 2, 2);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF3(28, 0x28, 3, 3);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF2(29, 0x29, 0, 3);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF2(30, 0x2A, 1, 0);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_O1(31, 0x2B, 2, 0);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_O1(32, 0x2C, 3, 1);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF2(33, 0x2D, 0, 1);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF2(34, 0x2E, 1, 2);
    MATRIX_ACCUM_CASES_FOR_INNER_2V_O1(35, 0x2F, 2, 1);
    MATRIX_ACCUM_CASES_FOR_INNER_4V_O1(36, 0x30, 3, 0);

#undef MATRIX_ACCUM_CASES_FOR_INNER_4V_O1
#undef MATRIX_ACCUM_CASES_FOR_INNER_2V_O1
#undef MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF2
#undef MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF2
#undef MATRIX_ACCUM_CASES_FOR_INNER_4V_OFF3
#undef MATRIX_ACCUM_CASES_FOR_INNER_2V_OFF3
#undef MATRIX_ACCUM_CASE_INNER_4V_O1
#undef MATRIX_ACCUM_CASE_INNER_2V_O1
#undef MATRIX_ACCUM_CASE_INNER_4V_OFF2
#undef MATRIX_ACCUM_CASE_INNER_2V_OFF2
#undef MATRIX_ACCUM_CASE_INNER_4V_OFF3
#undef MATRIX_ACCUM_CASE_INNER_2V_OFF3
#undef MATRIX_ACCUM_CASES_FOR_BASE
#undef MATRIX_ACCUM_CASE

    default:
      break;
  }
}
