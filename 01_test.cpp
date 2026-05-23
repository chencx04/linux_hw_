#include "gtest/gtest.h"

TEST(TestInt,TestTrue)
{
	EXPECT_TRUE(2==2);
}

TEST(TestInt,TestTrue2)
{
	EXPECT_FALSE(2==2);
}

TEST(TestInt,TestTrue3)
{
	EXPECT_TRUE(2<4);
}
