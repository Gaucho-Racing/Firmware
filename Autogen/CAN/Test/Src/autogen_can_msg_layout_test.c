// Checks the structs generated from Test/DBC/GRCAN_Layouts.dbc, one message per layout the generator handles.
// Each test packs random values into a frame the way the DBC says, copies the frame into the struct, and reads every field back.
// Sizes are checked by the _Static_asserts in the header.

#include <assert.h>
#include <stdint.h>
#include <string.h>

#include "GRCAN_MSG_DATA.h"
#include "GRCAN_MSG_ID.h"

#define ROUNDS 1000U

_Static_assert(GRCAN_HEARTBEAT == 0x00A, "A frame with no signals still gets a MSG ID");

static uint64_t state = 27U;

static uint64_t random_bits(unsigned bits)
{
	state ^= state << 13U;
	state ^= state >> 7U;
	state ^= state << 17U;
	return bits >= 64U ? state : state & ((UINT64_C(1) << bits) - 1U);
}

// DBC signals are little-endian: bit n of the frame is bit n % 8 of byte n / 8
static void put(uint8_t *frame, unsigned start, unsigned length, uint64_t value)
{
	for (unsigned i = 0U; i < length; i++) {
		if ((value >> i) & 1U) {
			frame[(start + i) / 8U] |= (uint8_t)(1U << ((start + i) % 8U));
		}
	}
}

static void test_flags(void)
{
	const uint64_t flag_a = random_bits(1), flag_b = random_bits(1), level = random_bits(8);
	uint8_t frame[2] = {0};
	put(frame, 0U, 1U, flag_a);
	put(frame, 1U, 1U, flag_b);
	put(frame, 8U, 8U, level);
	GRCAN_FLAGS_MSG msg;
	memcpy(&msg, frame, sizeof(frame));
	assert(msg.flag_a == flag_a && "Flags in one byte each get a bit-field");
	assert(msg.flag_b == flag_b);
	assert(msg.level == level);
}

static void test_shared_byte(void)
{
	const uint64_t current_1 = random_bits(12), good_1 = random_bits(1), fault_1 = random_bits(1), enabled_1 = random_bits(1);
	const uint64_t current_2 = random_bits(12), good_2 = random_bits(1);
	uint8_t frame[4] = {0};
	put(frame, 0U, 12U, current_1);
	put(frame, 12U, 1U, good_1);
	put(frame, 13U, 1U, fault_1);
	put(frame, 14U, 1U, enabled_1);
	put(frame, 16U, 12U, current_2);
	put(frame, 28U, 1U, good_2);
	GRCAN_SHARED_BYTE_MSG msg;
	memcpy(&msg, frame, sizeof(frame));
	assert(msg.current_1 == current_1 && "A 12-bit signal shares its last byte with flags");
	assert(msg.good_1 == good_1);
	assert(msg.fault_1 == fault_1);
	assert(msg.enabled_1 == enabled_1);
	assert(msg.current_2 == current_2 && "Bit 15 is skipped");
	assert(msg.good_2 == good_2);
}

static void test_packed_12(void)
{
	const uint64_t a = random_bits(12), b = random_bits(12), c = random_bits(12), d = random_bits(12);
	uint8_t frame[6] = {0};
	put(frame, 0U, 12U, a);
	put(frame, 12U, 12U, b);
	put(frame, 24U, 12U, c);
	put(frame, 36U, 12U, d);
	GRCAN_PACKED_12_MSG msg;
	memcpy(&msg, frame, sizeof(frame));
	assert(msg.a == a && "12-bit signals packed back to back");
	assert(msg.b == b);
	assert(msg.c == c);
	assert(msg.d == d);
}

static void test_odd_field(void)
{
	const uint64_t altitude = random_bits(32), count = random_bits(8), fix = random_bits(5), status = random_bits(19);
	uint8_t frame[8] = {0};
	put(frame, 0U, 32U, altitude);
	put(frame, 32U, 8U, count);
	put(frame, 40U, 5U, fix);
	put(frame, 45U, 19U, status);
	GRCAN_ODD_FIELD_MSG msg;
	memcpy(&msg, frame, sizeof(frame));
	assert(msg.altitude == altitude);
	assert(msg.count == count);
	assert(msg.fix == fix && "Fields that would run past the frame become bit-fields");
	assert(msg.status == status);
}

static void test_gaps(void)
{
	const uint64_t u = random_bits(8), v = random_bits(8), w = random_bits(8);
	uint8_t frame[6] = {0};
	put(frame, 0U, 8U, u);
	put(frame, 16U, 8U, v);
	put(frame, 32U, 8U, w);
	GRCAN_GAPS_MSG msg;
	memcpy(&msg, frame, sizeof(frame));
	assert(msg.u == u);
	assert(msg.v == v && "Gaps between fields are reserved");
	assert(msg.w == w);
}

static void test_unaligned(void)
{
	const uint64_t a = random_bits(16), b = random_bits(8);
	uint8_t frame[5] = {0};
	put(frame, 8U, 16U, a);
	put(frame, 24U, 8U, b);
	GRCAN_UNALIGNED_MSG msg;
	memcpy(&msg, frame, sizeof(frame));
	assert(msg.a == a && "A 16-bit field at an odd byte isn't padded");
	assert(msg.b == b);
}

static void test_signed(void)
{
	const uint64_t s = random_bits(16), t = random_bits(8);
	uint8_t frame[3] = {0};
	put(frame, 0U, 16U, s);
	put(frame, 16U, 8U, t);
	GRCAN_SIGNED_MSG msg;
	memcpy(&msg, frame, sizeof(frame));
	assert(msg.s == s && "Signed signals hold their raw bits");
	assert(msg.t == t);
}

static void test_wide(void)
{
	const uint64_t lat = random_bits(64);
	uint8_t frame[8] = {0};
	put(frame, 0U, 64U, lat);
	GRCAN_WIDE_MSG msg;
	memcpy(&msg, frame, sizeof(frame));
	assert(msg.lat == lat && "A double holds its raw bits");
}

int main(void)
{
	for (unsigned round = 0U; round < ROUNDS; round++) {
		test_flags();
		test_shared_byte();
		test_packed_12();
		test_odd_field();
		test_gaps();
		test_unaligned();
		test_signed();
		test_wide();
	}
	return 0;
}
