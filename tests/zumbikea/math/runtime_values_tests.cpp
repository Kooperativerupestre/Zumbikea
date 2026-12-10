#include <gtest/gtest.h>
#include <zumbikea/math/runtime_values.hpp>

namespace {
	using RuntimeInt = Zumbikea::Math::GenericRuntimeValue<int>;
} // namespace

TEST(RuntimeValuesTest, clamps_constructor_values_to_limits) {
	EXPECT_EQ(RuntimeInt(15, 10).value(), 10);
	EXPECT_EQ(RuntimeInt(-5, 10).value(), 0);
}

TEST(RuntimeValuesTest, clamps_set_values_to_limits) {
	RuntimeInt value(5, 10);

	EXPECT_EQ(value.set(15).value(), 10);
	EXPECT_EQ(value.set(-5).value(), 0);
}

TEST(RuntimeValuesTest, clamps_arithmetic_results_to_limits) {
	RuntimeInt value(5, 10);

	EXPECT_EQ((value += 10).value(), 10);
	EXPECT_EQ((value -= 20).value(), 0);
	EXPECT_EQ((value *= 10).value(), 0);

	value.set(5);
	EXPECT_EQ((value *= 10).value(), 10);
}

TEST(RuntimeValuesTest, clamps_value_when_runtime_limits_change) {
	RuntimeInt value(8, 10);

	value.set_max(5);
	EXPECT_EQ(value.value(), 5);

	value.set_min(-2);
	value.set(-5);
	EXPECT_EQ(value.value(), -2);
}
