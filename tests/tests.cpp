#include <gtest/gtest.h>
#include <sstream>
#include <stdexcept>
#include <utility>
#include "temperature.h"
#include "temperature_set.h"

namespace
{
    std::string str(const TemperatureSet &s)
    {
        std::ostringstream os;
        os << s;
        return os.str();
    }
}

TEST(TemperatureTest, CanonizationToCelsius)
{
    EXPECT_TRUE(Temperature(32, Unit::F) == Temperature(0, Unit::C));
    EXPECT_TRUE(Temperature(212, Unit::F) == Temperature(100, Unit::C));
    EXPECT_TRUE(Temperature(273.15, Unit::K) == Temperature(0, Unit::C));
    EXPECT_TRUE(Temperature(300, Unit::K) == Temperature(26.85, Unit::C));
}

TEST(TemperatureTest, InvalidValuesThrow)
{
    EXPECT_THROW(Temperature(-300, Unit::C), std::invalid_argument);
    EXPECT_THROW(Temperature(-500, Unit::F), std::invalid_argument);
    EXPECT_THROW(Temperature(-1, Unit::K), std::invalid_argument);
    EXPECT_NO_THROW(Temperature(0, Unit::K));
}

TEST(TemperatureTest, EqualityAndOrder)
{
    Temperature a(10, Unit::C), b(20, Unit::C);
    EXPECT_TRUE(a < b);
    EXPECT_FALSE(b < a);
    EXPECT_FALSE(a < a);
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a == Temperature(50, Unit::F));
}

TEST(TemperatureTest, OutputFormat)
{
    std::ostringstream os;
    os << Temperature(25, Unit::C);
    EXPECT_EQ(os.str(), "25 C");

    std::ostringstream os2;
    os2 << Temperature(32, Unit::F);
    EXPECT_EQ(os2.str(), "0 C");
}

TEST(TemperatureSetTest, EmptySet)
{
    TemperatureSet s;
    EXPECT_EQ(s.size(), 0u);
    EXPECT_TRUE(s.empty());
    EXPECT_FALSE(s.contains(Temperature(0, Unit::C)));
    EXPECT_EQ(str(s), "{ }");
}

TEST(TemperatureSetTest, AddNewAndDuplicate)
{
    TemperatureSet s;
    EXPECT_TRUE(s.add(Temperature(0, Unit::C)));
    EXPECT_FALSE(s.add(Temperature(0, Unit::C)));
    EXPECT_FALSE(s.add(Temperature(32, Unit::F)));
    EXPECT_FALSE(s.add(Temperature(273.15, Unit::K)));
    EXPECT_EQ(s.size(), 1u);
}

TEST(TemperatureSetTest, RemoveExistingAndMissing)
{
    TemperatureSet s;
    s.add(Temperature(10, Unit::C));
    s.add(Temperature(20, Unit::C));
    s.add(Temperature(30, Unit::C));

    EXPECT_TRUE(s.remove(Temperature(20, Unit::C)));
    EXPECT_FALSE(s.remove(Temperature(20, Unit::C)));
    EXPECT_EQ(s.size(), 2u);
    EXPECT_EQ(str(s), "{ 10 C, 30 C }");

    EXPECT_TRUE(s.remove(Temperature(30, Unit::C)));
    EXPECT_TRUE(s.remove(Temperature(10, Unit::C)));
    EXPECT_TRUE(s.empty());
}

TEST(TemperatureSetTest, ContainsAndCallOperatorAgree)
{
    TemperatureSet s;
    s.add(Temperature(15, Unit::C));
    Temperature in(15, Unit::C), out(16, Unit::C);
    EXPECT_TRUE(s.contains(in));
    EXPECT_TRUE(s(in));
    EXPECT_FALSE(s.contains(out));
    EXPECT_FALSE(s(out));
    EXPECT_EQ(s.contains(in), s(in));
}

TEST(TemperatureSetTest, CopyIsIndependent)
{
    TemperatureSet a;
    a.add(Temperature(1, Unit::C));
    a.add(Temperature(2, Unit::C));

    TemperatureSet b(a);
    b.add(Temperature(3, Unit::C));
    b.remove(Temperature(1, Unit::C));

    EXPECT_EQ(a.size(), 2u);
    EXPECT_TRUE(a.contains(Temperature(1, Unit::C)));
    EXPECT_FALSE(a.contains(Temperature(3, Unit::C)));
    EXPECT_EQ(b.size(), 2u);

    TemperatureSet c;
    c = a;
    c.add(Temperature(4, Unit::C));
    EXPECT_EQ(a.size(), 2u);
    EXPECT_EQ(c.size(), 3u);
}

TEST(TemperatureSetTest, MoveLeavesSourceEmpty)
{
    TemperatureSet a;
    a.add(Temperature(1, Unit::C));
    a.add(Temperature(2, Unit::C));

    TemperatureSet b(std::move(a));
    EXPECT_EQ(b.size(), 2u);
    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(a.add(Temperature(5, Unit::C)));
    EXPECT_EQ(a.size(), 1u);

    TemperatureSet c;
    c = std::move(b);
    EXPECT_EQ(c.size(), 2u);
    EXPECT_TRUE(b.empty());

    TemperatureSet empty_src;
    TemperatureSet d(std::move(empty_src));
    EXPECT_TRUE(d.empty());
}

TEST(TemperatureSetTest, UnionIntersectionDifference)
{
    TemperatureSet a, b;
    a += Temperature(0, Unit::C);
    a += Temperature(10, Unit::C);
    a += Temperature(20, Unit::C);
    b += Temperature(20, Unit::C);
    b += Temperature(30, Unit::C);

    TemperatureSet u = a | b;
    TemperatureSet i = a & b;
    TemperatureSet d = a - b;

    EXPECT_EQ(u.size(), 4u);
    EXPECT_TRUE(u.contains(Temperature(30, Unit::C)));
    EXPECT_EQ(str(i), "{ 20 C }");
    EXPECT_EQ(str(d), "{ 0 C, 10 C }");
    EXPECT_EQ(a.size(), 3u);
    EXPECT_EQ(b.size(), 2u);
    TemperatureSet e;
    EXPECT_TRUE((a & e).empty());
    EXPECT_TRUE((e - a).empty());
    EXPECT_TRUE((a - e) == a);
    EXPECT_TRUE((a | e) == a);
}

TEST(TemperatureSetTest, EqualityIgnoresOrder)
{
    TemperatureSet a, b;
    a += Temperature(1, Unit::C);
    a += Temperature(2, Unit::C);
    b += Temperature(2, Unit::C);
    b += Temperature(1, Unit::C);

    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);

    b += Temperature(3, Unit::C);
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
    TemperatureSet c, d;
    c += Temperature(1, Unit::C);
    d += Temperature(2, Unit::C);
    EXPECT_TRUE(c != d);
}

TEST(TemperatureSetTest, OutputFormatKeepsInsertionOrder)
{
    TemperatureSet s;
    s += Temperature(20, Unit::C);
    s += Temperature(10, Unit::C);
    EXPECT_EQ(str(s), "{ 20 C, 10 C }");
}

TEST(TemperatureSetTest, StressThousandAdds)
{
    TemperatureSet s;
    for (int i = 0; i < 1000; ++i)
    {
        EXPECT_TRUE(s.add(Temperature(i, Unit::C)));
    }
    EXPECT_EQ(s.size(), 1000u);
    for (int i = 0; i < 1000; ++i)
    {
        EXPECT_FALSE(s.add(Temperature(i, Unit::C)));
    }
    EXPECT_EQ(s.size(), 1000u);
    EXPECT_TRUE(s.contains(Temperature(999, Unit::C)));
}

TEST(TemperatureSetTest, SelfAssignmentAndChaining)
{
    TemperatureSet s;
    s += Temperature(1, Unit::C);
    s += Temperature(2, Unit::C);

    TemperatureSet &ref = s;
    s = ref;
    EXPECT_EQ(s.size(), 2u);

    TemperatureSet &mref = s;
    s = std::move(mref);
    EXPECT_EQ(s.size(), 2u);

    (s += Temperature(3, Unit::C)) += Temperature(4, Unit::C);
    s -= Temperature(1, Unit::C);
    EXPECT_EQ(s.size(), 3u);
    EXPECT_FALSE(s.contains(Temperature(1, Unit::C)));
}
