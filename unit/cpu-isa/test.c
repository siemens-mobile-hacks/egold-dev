#include "irq.h"
#include "printf.h"
#include "test.h"

#define FLAG_N CORE_PSW_N
#define FLAG_C CORE_PSW_C
#define FLAG_V CORE_PSW_V
#define FLAG_Z CORE_PSW_Z
#define FLAG_E CORE_PSW_E
#define ALL_FLAGS (FLAG_N | FLAG_C | FLAG_V | FLAG_Z | FLAG_E)

struct isa_case {
	const char *name;
	uint32_t (*run)(uint16_t destination, uint16_t source, uint16_t flags);
	uint16_t destination;
	uint16_t source;
	uint16_t flags;
	uint16_t expected_result;
	uint16_t expected_flags;
};

struct md_case {
	const char *name;
	uint32_t (*run)(uint32_t dividend, uint16_t operand, uint16_t flags);
	uint32_t dividend;
	uint16_t operand;
	uint32_t expected_md;
	uint16_t expected_flags;
	bool is_result_valid;
};

struct condition_case {
	const char *name;
	uint16_t (*is_taken)(uint16_t flags);
	uint32_t expected_mask;
};

volatile uint16_t isa_flags;
volatile uint16_t isa_interrupt_psw;

uint32_t isa_add(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_addc(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_sub(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_subc(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_cmp(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_addb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_addcb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_subb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_subcb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_cmpb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_and(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_andb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_or(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_orb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_xor(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_xorb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_neg(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_negb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_cpl(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_cplb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_shl(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_shr(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_ashr(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_rol(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_ror(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_prior(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_cmpi1(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_cmpi2(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_cmpd1(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_cmpd2(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_mov(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_movb(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_movbs(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_movbz(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_push_pop(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_band(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bor(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bxor(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bcmp(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bset(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bclr(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bmov(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bmovn(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bfldl(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bfldh(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_bfldh_zero(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_nop(uint16_t destination, uint16_t source, uint16_t flags);
uint32_t isa_mul(uint32_t dividend, uint16_t operand, uint16_t flags);
uint32_t isa_mulu(uint32_t dividend, uint16_t operand, uint16_t flags);
uint32_t isa_div(uint32_t dividend, uint16_t operand, uint16_t flags);
uint32_t isa_divu(uint32_t dividend, uint16_t operand, uint16_t flags);
uint32_t isa_divl(uint32_t dividend, uint16_t operand, uint16_t flags);
uint32_t isa_divlu(uint32_t dividend, uint16_t operand, uint16_t flags);
uint16_t isa_cc_uc(uint16_t flags);
uint16_t isa_cc_z(uint16_t flags);
uint16_t isa_cc_nz(uint16_t flags);
uint16_t isa_cc_v(uint16_t flags);
uint16_t isa_cc_nv(uint16_t flags);
uint16_t isa_cc_n(uint16_t flags);
uint16_t isa_cc_nn(uint16_t flags);
uint16_t isa_cc_c(uint16_t flags);
uint16_t isa_cc_nc(uint16_t flags);
uint16_t isa_cc_sgt(uint16_t flags);
uint16_t isa_cc_sle(uint16_t flags);
uint16_t isa_cc_slt(uint16_t flags);
uint16_t isa_cc_sge(uint16_t flags);
uint16_t isa_cc_ugt(uint16_t flags);
uint16_t isa_cc_ule(uint16_t flags);
uint16_t isa_cc_net(uint16_t flags);

uint32_t isa_interrupted_0(uint32_t dividend, uint16_t divisor);
uint32_t isa_interrupted_1(uint32_t dividend, uint16_t divisor);
uint32_t isa_interrupted_2(uint32_t dividend, uint16_t divisor);
uint32_t isa_interrupted_3(uint32_t dividend, uint16_t divisor);
uint32_t isa_interrupted_4(uint32_t dividend, uint16_t divisor);
void isa_divide_interrupt(void);

static uint32_t (*const INTERRUPTED_DIVISIONS[])(uint32_t dividend, uint16_t divisor) = {
	isa_interrupted_0, isa_interrupted_1, isa_interrupted_2, isa_interrupted_3, isa_interrupted_4,
};

// The expected values follow the C166 Family Instruction Set Manual V2.0.
static const struct isa_case ISA_CASES[] = {
	{ "ADD", isa_add, 0x7FFF, 0x0001, ALL_FLAGS, 0x8000, FLAG_V | FLAG_N },
	{ "ADD", isa_add, 0xFFFF, 0x0001, 0, 0x0000, FLAG_Z | FLAG_C },
	{ "ADD", isa_add, 0x1234, 0x8000, 0, 0x9234, FLAG_E | FLAG_N },
	{ "ADD", isa_add, 0x8000, 0x8000, 0, 0x0000, FLAG_E | FLAG_Z | FLAG_V | FLAG_C },
	{ "ADDC", isa_addc, 0xFFFF, 0x0000, FLAG_Z | FLAG_C, 0x0000, FLAG_Z | FLAG_C },
	{ "ADDC", isa_addc, 0xFFFF, 0x0000, FLAG_C, 0x0000, FLAG_C },
	{ "ADDC", isa_addc, 0x7FFF, 0x0000, FLAG_C, 0x8000, FLAG_V | FLAG_N },
	{ "ADDC", isa_addc, 0x0001, 0x8000, 0, 0x8001, FLAG_E | FLAG_N },
	{ "SUB", isa_sub, 0x0000, 0x0001, 0, 0xFFFF, FLAG_C | FLAG_N },
	{ "SUB", isa_sub, 0x8000, 0x0001, ALL_FLAGS, 0x7FFF, FLAG_V },
	{ "SUB", isa_sub, 0x0005, 0x0005, 0, 0x0000, FLAG_Z },
	{ "SUB", isa_sub, 0x0000, 0x8000, 0, 0x8000, FLAG_E | FLAG_V | FLAG_C | FLAG_N },
	{ "SUBC", isa_subc, 0x0001, 0x0000, FLAG_Z | FLAG_C, 0x0000, FLAG_Z },
	{ "SUBC", isa_subc, 0x0001, 0x0000, FLAG_C, 0x0000, 0 },
	{ "SUBC", isa_subc, 0x8000, 0x0000, FLAG_C, 0x7FFF, FLAG_V },
	{ "SUBC", isa_subc, 0x0000, 0xFFFF, FLAG_C, 0x0000, FLAG_C },
	{ "CMP", isa_cmp, 0x0005, 0x0005, 0, 0x0005, FLAG_Z },
	{ "CMP", isa_cmp, 0x0000, 0x0001, 0, 0x0000, FLAG_C | FLAG_N },
	{ "CMP", isa_cmp, 0x8000, 0x0001, 0, 0x8000, FLAG_V },
	{ "CMP", isa_cmp, 0x7FFF, 0x8000, 0, 0x7FFF, FLAG_E | FLAG_V | FLAG_C | FLAG_N },
	{ "ADDB", isa_addb, 0x127F, 0x0001, ALL_FLAGS, 0x1280, FLAG_V | FLAG_N },
	{ "ADDB", isa_addb, 0x12FF, 0x0001, 0, 0x1200, FLAG_Z | FLAG_C },
	{ "ADDB", isa_addb, 0x1280, 0x5580, 0, 0x1200, FLAG_E | FLAG_Z | FLAG_V | FLAG_C },
	{ "ADDCB", isa_addcb, 0x12FF, 0x0000, FLAG_Z | FLAG_C, 0x1200, FLAG_Z | FLAG_C },
	{ "ADDCB", isa_addcb, 0x12FF, 0x0000, FLAG_C, 0x1200, FLAG_C },
	{ "SUBB", isa_subb, 0x1200, 0x0001, 0, 0x12FF, FLAG_C | FLAG_N },
	{ "SUBB", isa_subb, 0x1280, 0x0001, 0, 0x127F, FLAG_V },
	{ "SUBCB", isa_subcb, 0x1201, 0x0000, FLAG_Z | FLAG_C, 0x1200, FLAG_Z },
	{ "SUBCB", isa_subcb, 0x1201, 0x0000, FLAG_C, 0x1200, 0 },
	{ "CMPB", isa_cmpb, 0x1205, 0x3405, 0, 0x1205, FLAG_Z },
	{ "CMPB", isa_cmpb, 0x1200, 0x0080, 0, 0x1200, FLAG_E | FLAG_V | FLAG_C | FLAG_N },
	{ "AND", isa_and, 0xF0F0, 0x8000, ALL_FLAGS, 0x8000, FLAG_E | FLAG_N },
	{ "AND", isa_and, 0x00FF, 0xFF00, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "ANDB", isa_andb, 0x12F0, 0x3480, ALL_FLAGS, 0x1280, FLAG_E | FLAG_N },
	{ "OR", isa_or, 0xF0F0, 0x8000, ALL_FLAGS, 0xF0F0, FLAG_E | FLAG_N },
	{ "OR", isa_or, 0x0000, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "ORB", isa_orb, 0x12F0, 0x3480, ALL_FLAGS, 0x12F0, FLAG_E | FLAG_N },
	{ "XOR", isa_xor, 0xF0F0, 0x8000, ALL_FLAGS, 0x70F0, FLAG_E },
	{ "XOR", isa_xor, 0x00FF, 0x00FF, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "XORB", isa_xorb, 0x12F0, 0x3480, ALL_FLAGS, 0x1270, FLAG_E },
	{ "NEG", isa_neg, 0x0000, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "NEG", isa_neg, 0x0001, 0x0000, ALL_FLAGS, 0xFFFF, FLAG_C | FLAG_N },
	{ "NEG", isa_neg, 0x8000, 0x0000, ALL_FLAGS, 0x8000, FLAG_E | FLAG_V | FLAG_C | FLAG_N },
	{ "NEGB", isa_negb, 0x1200, 0x0000, ALL_FLAGS, 0x1200, FLAG_Z },
	{ "NEGB", isa_negb, 0x1201, 0x0000, ALL_FLAGS, 0x12FF, FLAG_C | FLAG_N },
	{ "NEGB", isa_negb, 0x1280, 0x0000, ALL_FLAGS, 0x1280, FLAG_E | FLAG_V | FLAG_C | FLAG_N },
	{ "CPL", isa_cpl, 0xFFFF, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "CPL", isa_cpl, 0x8000, 0x0000, ALL_FLAGS, 0x7FFF, FLAG_E },
	{ "CPL", isa_cpl, 0x00FF, 0x0000, ALL_FLAGS, 0xFF00, FLAG_N },
	{ "CPLB", isa_cplb, 0x12FF, 0x0000, ALL_FLAGS, 0x1200, FLAG_Z },
	{ "CPLB", isa_cplb, 0x1280, 0x0000, ALL_FLAGS, 0x127F, FLAG_E },
	{ "SHL", isa_shl, 0x4001, 0x0001, ALL_FLAGS, 0x8002, FLAG_N },
	{ "SHL", isa_shl, 0x4001, 0x0002, ALL_FLAGS, 0x0004, FLAG_C },
	{ "SHL", isa_shl, 0x0001, 0x0000, ALL_FLAGS, 0x0001, 0 },
	{ "SHL", isa_shl, 0x0001, 0x0011, ALL_FLAGS, 0x0002, 0 },
	{ "SHL", isa_shl, 0x8000, 0x0001, ALL_FLAGS, 0x0000, FLAG_Z | FLAG_C },
	{ "SHR", isa_shr, 0x0001, 0x0001, ALL_FLAGS, 0x0000, FLAG_Z | FLAG_C },
	{ "SHR", isa_shr, 0x0003, 0x0002, ALL_FLAGS, 0x0000, FLAG_Z | FLAG_V | FLAG_C },
	{ "SHR", isa_shr, 0x8006, 0x0003, ALL_FLAGS, 0x1000, FLAG_V | FLAG_C },
	{ "SHR", isa_shr, 0x8000, 0x0000, ALL_FLAGS, 0x8000, FLAG_N },
	{ "SHR", isa_shr, 0x8000, 0x000F, ALL_FLAGS, 0x0001, 0 },
	{ "ASHR", isa_ashr, 0x8001, 0x0001, ALL_FLAGS, 0xC000, FLAG_C | FLAG_N },
	{ "ASHR", isa_ashr, 0x8003, 0x0002, ALL_FLAGS, 0xE000, FLAG_V | FLAG_C | FLAG_N },
	{ "ASHR", isa_ashr, 0x8000, 0x000F, ALL_FLAGS, 0xFFFF, FLAG_N },
	{ "ASHR", isa_ashr, 0x7FFE, 0x0003, ALL_FLAGS, 0x0FFF, FLAG_V | FLAG_C },
	{ "ROL", isa_rol, 0x8001, 0x0001, ALL_FLAGS, 0x0003, FLAG_C },
	{ "ROL", isa_rol, 0x4000, 0x0002, ALL_FLAGS, 0x0001, FLAG_C },
	{ "ROL", isa_rol, 0x1234, 0x0000, ALL_FLAGS, 0x1234, 0 },
	{ "ROR", isa_ror, 0x0001, 0x0001, ALL_FLAGS, 0x8000, FLAG_C | FLAG_N },
	{ "ROR", isa_ror, 0x0003, 0x0002, ALL_FLAGS, 0xC000, FLAG_V | FLAG_C | FLAG_N },
	{ "ROR", isa_ror, 0x1234, 0x0000, ALL_FLAGS, 0x1234, 0 },
	{ "PRIOR", isa_prior, 0xAAAA, 0x8000, ALL_FLAGS, 0x0000, 0 },
	{ "PRIOR", isa_prior, 0xAAAA, 0x0001, ALL_FLAGS, 0x000F, 0 },
	{ "PRIOR", isa_prior, 0xAAAA, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "PRIOR", isa_prior, 0xAAAA, 0x0FFF, ALL_FLAGS, 0x0004, 0 },
	{ "CMPI1", isa_cmpi1, 0x0005, 0x0000, ALL_FLAGS, 0x0006, FLAG_Z },
	{ "CMPI1", isa_cmpi1, 0x0004, 0x0000, ALL_FLAGS, 0x0005, FLAG_C | FLAG_N },
	{ "CMPI2", isa_cmpi2, 0x0005, 0x0000, ALL_FLAGS, 0x0007, FLAG_Z },
	{ "CMPI2", isa_cmpi2, 0x0004, 0x0000, ALL_FLAGS, 0x0006, FLAG_C | FLAG_N },
	{ "CMPD1", isa_cmpd1, 0x0005, 0x0000, ALL_FLAGS, 0x0004, FLAG_Z },
	{ "CMPD1", isa_cmpd1, 0x0004, 0x0000, ALL_FLAGS, 0x0003, FLAG_C | FLAG_N },
	{ "CMPD2", isa_cmpd2, 0x0005, 0x0000, ALL_FLAGS, 0x0003, FLAG_Z },
	{ "CMPD2", isa_cmpd2, 0x0004, 0x0000, ALL_FLAGS, 0x0002, FLAG_C | FLAG_N },
	{ "MOV", isa_mov, 0xAAAA, 0x0000, FLAG_V | FLAG_C, 0x0000, FLAG_Z | FLAG_V | FLAG_C },
	{ "MOV", isa_mov, 0xAAAA, 0x8000, FLAG_V | FLAG_C, 0x8000, FLAG_E | FLAG_V | FLAG_C | FLAG_N },
	{ "MOV", isa_mov, 0xAAAA, 0x1234, FLAG_V | FLAG_C, 0x1234, FLAG_V | FLAG_C },
	{ "MOVB", isa_movb, 0x12AA, 0x3400, FLAG_V | FLAG_C, 0x1200, FLAG_Z | FLAG_V | FLAG_C },
	{ "MOVB", isa_movb, 0x12AA, 0x3480, FLAG_V | FLAG_C, 0x1280, FLAG_E | FLAG_V | FLAG_C | FLAG_N },
	{ "MOVB", isa_movb, 0x12AA, 0x347F, FLAG_V | FLAG_C, 0x127F, FLAG_V | FLAG_C },
	{ "MOVBS", isa_movbs, 0xAAAA, 0x3400, FLAG_E | FLAG_V | FLAG_C, 0x0000, FLAG_Z | FLAG_V | FLAG_C },
	{ "MOVBS", isa_movbs, 0xAAAA, 0x3480, FLAG_E | FLAG_V | FLAG_C, 0xFF80, FLAG_V | FLAG_C | FLAG_N },
	{ "MOVBZ", isa_movbz, 0xAAAA, 0x3400, FLAG_E | FLAG_V | FLAG_C | FLAG_N, 0x0000, FLAG_Z | FLAG_V | FLAG_C },
	{ "MOVBZ", isa_movbz, 0xAAAA, 0x3480, FLAG_E | FLAG_V | FLAG_C | FLAG_N, 0x0080, FLAG_V | FLAG_C },
	{ "PUSH, POP", isa_push_pop, 0xAAAA, 0x0000, FLAG_V | FLAG_C, 0x0000, FLAG_Z | FLAG_V | FLAG_C },
	{ "PUSH, POP", isa_push_pop, 0xAAAA, 0x8000, FLAG_V | FLAG_C, 0x8000, FLAG_E | FLAG_V | FLAG_C | FLAG_N },
	{ "BAND", isa_band, 0x0000, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "BAND", isa_band, 0x0010, 0x0000, ALL_FLAGS, 0x0000, FLAG_V | FLAG_N },
	{ "BAND", isa_band, 0x0000, 0x0200, ALL_FLAGS, 0x0000, FLAG_V | FLAG_N },
	{ "BAND", isa_band, 0x0010, 0x0200, ALL_FLAGS, 0x0010, FLAG_V | FLAG_C },
	{ "BOR", isa_bor, 0x0000, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "BOR", isa_bor, 0x0010, 0x0000, ALL_FLAGS, 0x0010, FLAG_V | FLAG_N },
	{ "BOR", isa_bor, 0x0000, 0x0200, ALL_FLAGS, 0x0010, FLAG_V | FLAG_N },
	{ "BOR", isa_bor, 0x0010, 0x0200, ALL_FLAGS, 0x0010, FLAG_V | FLAG_C },
	{ "BXOR", isa_bxor, 0x0000, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "BXOR", isa_bxor, 0x0010, 0x0000, ALL_FLAGS, 0x0010, FLAG_V | FLAG_N },
	{ "BXOR", isa_bxor, 0x0000, 0x0200, ALL_FLAGS, 0x0010, FLAG_V | FLAG_N },
	{ "BXOR", isa_bxor, 0x0010, 0x0200, ALL_FLAGS, 0x0000, FLAG_V | FLAG_C },
	{ "BCMP", isa_bcmp, 0x0000, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "BCMP", isa_bcmp, 0x0010, 0x0000, ALL_FLAGS, 0x0010, FLAG_V | FLAG_N },
	{ "BCMP", isa_bcmp, 0x0000, 0x0200, ALL_FLAGS, 0x0000, FLAG_V | FLAG_N },
	{ "BCMP", isa_bcmp, 0x0010, 0x0200, ALL_FLAGS, 0x0010, FLAG_V | FLAG_C },
	{ "BSET", isa_bset, 0x0000, 0x0000, ALL_FLAGS, 0x0010, FLAG_Z },
	{ "BCLR", isa_bclr, 0x0000, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "BMOV", isa_bmov, 0x0000, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "BMOVN", isa_bmovn, 0x0000, 0x0000, ALL_FLAGS, 0x0010, FLAG_Z },
	{ "BSET", isa_bset, 0x0010, 0x0000, ALL_FLAGS, 0x0010, FLAG_N },
	{ "BCLR", isa_bclr, 0x0010, 0x0000, ALL_FLAGS, 0x0000, FLAG_N },
	{ "BMOV", isa_bmov, 0x0000, 0x0200, ALL_FLAGS, 0x0010, FLAG_N },
	{ "BMOVN", isa_bmovn, 0x0000, 0x0200, ALL_FLAGS, 0x0000, FLAG_N },
	{ "BFLDL", isa_bfldl, 0xFFFF, 0x0000, ALL_FLAGS, 0xFFD7, FLAG_N },
	{ "BFLDL", isa_bfldl, 0x8000, 0x0000, ALL_FLAGS, 0x8014, FLAG_N },
	{ "BFLDH", isa_bfldh, 0xFFFF, 0x0000, ALL_FLAGS, 0xD7FF, FLAG_N },
	{ "BFLDH", isa_bfldh, 0x00FF, 0x0000, ALL_FLAGS, 0x14FF, 0 },
	{ "BFLDH", isa_bfldh_zero, 0x3C00, 0x0000, ALL_FLAGS, 0x0000, FLAG_Z },
	{ "NOP", isa_nop, 0x1234, 0x0000, ALL_FLAGS, 0x1234, ALL_FLAGS },
	{ "NOP", isa_nop, 0x1234, 0x0000, 0, 0x1234, 0 },
};

static const struct md_case MD_CASES[] = {
	{ "MUL", isa_mul, 0x00008000UL, 0x8000, 0x40000000UL, FLAG_V, true },
	{ "MUL", isa_mul, 0x0000FFFFUL, 0x0001, 0xFFFFFFFFUL, FLAG_N, true },
	{ "MUL", isa_mul, 0x00000100UL, 0x0080, 0x00008000UL, FLAG_V, true },
	{ "MUL", isa_mul, 0x00000003UL, 0x0004, 0x0000000CUL, 0, true },
	{ "MUL", isa_mul, 0x00000000UL, 0x1234, 0x00000000UL, FLAG_Z, true },
	{ "MULU", isa_mulu, 0x0000FFFFUL, 0xFFFF, 0xFFFE0001UL, FLAG_V | FLAG_N, true },
	{ "MULU", isa_mulu, 0x00000100UL, 0x00FF, 0x0000FF00UL, 0, true },
	{ "MULU", isa_mulu, 0x00000100UL, 0x0100, 0x00010000UL, FLAG_V, true },
	{ "MULU", isa_mulu, 0x0000C000UL, 0x0001, 0x0000C000UL, 0, true },
	{ "DIV", isa_div, 0xA55AFC18UL, 0x001E, 0xFFF6FFDFUL, FLAG_N, true },
	{ "DIV", isa_div, 0xFFFF0007UL, 0xFFFE, 0x0001FFFDUL, FLAG_N, true },
	{ "DIV", isa_div, 0x00000003UL, 0x0005, 0x00030000UL, FLAG_Z, true },
	{ "DIV", isa_div, 0x00000005UL, 0x0000, 0x00000000UL, FLAG_V, false },
	{ "DIV", isa_div, 0x00008000UL, 0xFFFF, 0x00000000UL, FLAG_V, false },
	{ "DIVU", isa_divu, 0xA55AFC18UL, 0x001E, 0x00060867UL, 0, true },
	{ "DIVU", isa_divu, 0x0000FFFFUL, 0x0001, 0x0000FFFFUL, FLAG_N, true },
	{ "DIVU", isa_divu, 0x00000005UL, 0x0000, 0x00000000UL, FLAG_V, false },
	{ "DIVL", isa_divl, 0xFFFE7960UL, 0x012C, 0xFF9CFEB3UL, FLAG_N, true },
	{ "DIVL", isa_divl, 0x000186A0UL, 0xFED4, 0x0064FEB3UL, FLAG_N, true },
	{ "DIVL", isa_divl, 0x80000000UL, 0xFFFF, 0x00000000UL, FLAG_V, false },
	{ "DIVL", isa_divl, 0x00010000UL, 0x0000, 0x00000000UL, FLAG_V, false },
	{ "DIVLU", isa_divlu, 0x00010000UL, 0x0002, 0x00008000UL, FLAG_N, true },
	{ "DIVLU", isa_divlu, 0xFFFEFFFFUL, 0xFFFF, 0xFFFEFFFFUL, FLAG_N, true },
	{ "DIVLU", isa_divlu, 0x00010000UL, 0x0001, 0x00000000UL, FLAG_V, false },
	{ "DIVLU", isa_divlu, 0x00000001UL, 0x0000, 0x00000000UL, FLAG_V, false },
};

// Bit N of a mask is the condition with the five flags of PSW equal to N.
static const struct condition_case CONDITION_CASES[] = {
	{ "cc_UC", isa_cc_uc, 0xFFFFFFFFUL },
	{ "cc_Z", isa_cc_z, 0xFF00FF00UL },
	{ "cc_NZ", isa_cc_nz, 0x00FF00FFUL },
	{ "cc_V", isa_cc_v, 0xF0F0F0F0UL },
	{ "cc_NV", isa_cc_nv, 0x0F0F0F0FUL },
	{ "cc_N", isa_cc_n, 0xAAAAAAAAUL },
	{ "cc_NN", isa_cc_nn, 0x55555555UL },
	{ "cc_C", isa_cc_c, 0xCCCCCCCCUL },
	{ "cc_NC", isa_cc_nc, 0x33333333UL },
	{ "cc_SGT", isa_cc_sgt, 0x00A500A5UL },
	{ "cc_SLE", isa_cc_sle, 0xFF5AFF5AUL },
	{ "cc_SLT", isa_cc_slt, 0x5A5A5A5AUL },
	{ "cc_SGE", isa_cc_sge, 0xA5A5A5A5UL },
	{ "cc_UGT", isa_cc_ugt, 0x00330033UL },
	{ "cc_ULE", isa_cc_ule, 0xFFCCFFCCUL },
	{ "cc_NET", isa_cc_net, 0x000000FFUL },
};

static void test_instructions(void) {
	test_category("Results and flags");
	for (unsigned int index = 0; index < ARRAY_SIZE(ISA_CASES); index++) {
		const struct isa_case *isa = &ISA_CASES[index];
		uint32_t actual = isa->run(isa->destination, isa->source, isa->flags) & (((uint32_t) ALL_FLAGS << 16) | 0xFFFF);
		uint32_t expected = ((uint32_t) isa->expected_flags << 16) | isa->expected_result;
		char name[48];
		snprintf(name, sizeof(name), "%s %04X, %04X with flags %02X", isa->name, isa->destination, isa->source, isa->flags);
		test_eq_u32(name, expected, actual);
	}
}

static void test_multiply_divide(void) {
	test_category("Multiplication and division");
	for (unsigned int index = 0; index < ARRAY_SIZE(MD_CASES); index++) {
		const struct md_case *md = &MD_CASES[index];
		uint32_t result = md->run(md->dividend, md->operand, ALL_FLAGS);
		uint16_t flags = isa_flags & ALL_FLAGS;
		char name[48];
		snprintf(name, sizeof(name), "%s %08lX, %04X", md->name, md->dividend, md->operand);
		if (md->is_result_valid) {
			test_eq_u32(name, md->expected_md, result);
			test_eq_u32("flags", md->expected_flags, flags);
		} else {
			printf("# %s: MD=%08lX, flags %02X\n", name, result, flags);
			test_check(name, (flags & FLAG_V) != 0);
		}
	}
}

static void test_conditions(void) {
	test_category("Conditions");
	for (unsigned int index = 0; index < ARRAY_SIZE(CONDITION_CASES); index++) {
		const struct condition_case *condition = &CONDITION_CASES[index];
		uint32_t mask = 0;
		for (uint16_t flags = 0; flags <= ALL_FLAGS; flags++) {
			if (condition->is_taken(flags))
				mask |= 1UL << flags;
		}
		test_eq_u32(condition->name, condition->expected_mask, mask);
	}
}

static void test_interrupted_division(void) {
	test_category("Interrupted division");
	GPT_T4CON = 0;
	irq_set_handler(GPT_T4_IRQ, isa_divide_interrupt);
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	uint16_t interrupted = 0;
	for (unsigned int delay = 0; delay < ARRAY_SIZE(INTERRUPTED_DIVISIONS); delay++) {
		isa_interrupt_psw = 0;
		CORE_PSW |= CORE_PSW_IEN;
		uint32_t result = INTERRUPTED_DIVISIONS[delay](0x12345678, 0x4321);
		CORE_PSW &= ~CORE_PSW_IEN;
		printf("# %u NOPs before DIVLU: PSW %04X in the handler\n", delay, isa_interrupt_psw);
		test_eq_u32("the division ends with the right result", 0x1F8C456CUL, result);
		if (isa_interrupt_psw & CORE_PSW_MULIP)
			interrupted++;
	}
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	// QEMU runs a division as one step: a check for requests inside of it would slow down every division.
	// The interrupt comes after the division there, so MULIP is never set.
	if (test_is_qemu()) {
		test_skip("the interrupt splits the division and sets MULIP", "QEMU runs MUL and DIV at once");
	} else {
		test_check("the interrupt splits the division and sets MULIP", interrupted != 0);
	}
}

static void test_md_in_use(void) {
	test_category("MDRIU");
	CORE_MDC = 0;
	isa_mulu(3, 4, 0);
	uint16_t after_read = CORE_MDC;
	CORE_MDL = 1;
	uint16_t after_write = CORE_MDC;
	(void) CORE_MDL;
	uint16_t after_second_read = CORE_MDC;
	test_eq_u32("a write of MD marks it as used", CORE_MDC_MDRIU, after_write);
	test_eq_u32("a read of MDL frees it", 0, after_read | after_second_read);
}

int main(void) {
	test_start("Instruction set");
	test_instructions();
	test_multiply_divide();
	test_conditions();
	test_md_in_use();
	test_interrupted_division();
	return test_finish();
}
