#include <gtest/gtest.h>
#include <zumbikea/zumbikea.hpp>

TEST(LibraryTest, initializes) {
	EXPECT_NO_THROW(Zumbikea::initialize());
}
