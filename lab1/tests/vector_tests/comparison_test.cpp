#include <gtest/gtest.h>

#include <functional>
#include <algorithm>
#include <set>

import lab1.vector;

using lab1::vector::Vector;

TEST(VectorEquality, ComparesAllSixCoordinatesExactly)
{
    EXPECT_TRUE (Vector(1, 2, 3, 4, 5, 6) == Vector(1, 2, 3, 4, 5, 6));
    EXPECT_FALSE(Vector(1, 2, 3, 4, 5, 6) != Vector(1, 2, 3, 4, 5, 6));
}

TEST(VectorEquality, SameFreeVectorWithDifferentOriginIsNotEqual)
{
    EXPECT_NE(Vector(1, 2, 3, 4, 5, 6), Vector(0, 0, 0, 3, 3, 3));
}

TEST(VectorEquality, NegativeZeroEqualsZero)
{
    EXPECT_EQ(Vector(-0.0, 0, 0), Vector(0.0, 0, 0));
}

TEST(VectorEquality, NoTolerance)
{
    EXPECT_NE(Vector(0.1 + 0.2, 0, 0), Vector(0.3, 0, 0));
}

TEST(VectorOrdering, ComparesByLength)
{
    const Vector shorter(1, 0, 0);
    const Vector longer (0, 2, 0);

    EXPECT_TRUE (shorter <  longer);
    EXPECT_TRUE (shorter <= longer);
    EXPECT_TRUE (longer  >  shorter);
    EXPECT_TRUE (longer  >= shorter);
    EXPECT_FALSE(longer  <  shorter);
}

TEST(VectorOrdering, EqualLengthsAreIncomparableButNotEqual)
{
    const Vector i(1, 0, 0);
    const Vector j(0, 1, 0);

    EXPECT_FALSE(i < j);
    EXPECT_FALSE(j < i);
    EXPECT_TRUE (i <= j);
    EXPECT_TRUE (i >= j);
    EXPECT_NE   (i, j);
}

TEST(VectorOrdering, SetTreatsEqualLengthsAsOneElement)
{
    const std::set<Vector> vectors{Vector(1, 0, 0), Vector(0, 1, 0)};

    EXPECT_EQ(vectors.size(), 1);
}

TEST(VectorOrdering, SortingOrderingSucces)
{
    Vector vectors[]{
            Vector(3, 0, 0), 
            Vector(0, 0, 1),
            Vector(4, 0, 0),
            Vector(0, 2, 0)};

    std::sort(vectors, vectors + sizeof(vectors) / sizeof(Vector), std::less<Vector>());

    EXPECT_EQ(vectors[0], Vector(0, 0, 1));
    EXPECT_EQ(vectors[1], Vector(0, 2, 0));
    EXPECT_EQ(vectors[2], Vector(3, 0, 0));
    EXPECT_EQ(vectors[3], Vector(4, 0, 0));

    std::sort(vectors, vectors + sizeof(vectors) / sizeof(Vector), std::greater<Vector>());

    EXPECT_EQ(vectors[0], Vector(4, 0, 0));
    EXPECT_EQ(vectors[1], Vector(3, 0, 0));
    EXPECT_EQ(vectors[2], Vector(0, 2, 0));
    EXPECT_EQ(vectors[3], Vector(0, 0, 1));
}
