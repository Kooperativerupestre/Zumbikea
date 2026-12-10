#include <gtest/gtest.h>
#include <zumbikea/math/compile_values.hpp>

namespace {
	using LimitedInt = Zumbikea::Math::GenericLimitedValue<int, 10, 0>;
} // namespace

TEST(CompileValuesTest, clamps_constructor_values_to_limits) {
	EXPECT_EQ(LimitedInt(15).value(), 10);
	EXPECT_EQ(LimitedInt(-5).value(), 0);
}

TEST(CompileValuesTest, clamps_set_values_to_limits) {
	LimitedInt value(5);

	EXPECT_EQ(value.set(15).value(), 10);
	EXPECT_EQ(value.set(-5).value(), 0);
}

TEST(CompileValuesTest, clamps_arithmetic_results_to_limits) {
	LimitedInt value(5);

	EXPECT_EQ((value += 10).value(), 10);
	EXPECT_EQ((value -= 20).value(), 0);
	EXPECT_EQ((value *= 10).value(), 0);

	value.set(5);
	EXPECT_EQ((value *= 10).value(), 10);
}
