#include <gtest/gtest.h>

#include <random>
#include <stdexcept>
#include <string>

#include "BitArray.h"

namespace {

const int W = sizeof(unsigned long) * 8;

std::string ones(int n) { return std::string(n, '1'); }
std::string zeros(int n) { return std::string(n, '0'); }

bool bit(const BitArray& a, int i) { return a[i]; }

BitArray naiveShl(const BitArray& a, int n) {
    BitArray r(a.size());
    for (int i = n; i < a.size(); i++) {
        r.set(i, bit(a, i - n));
    }
    return r;
}

BitArray naiveShr(const BitArray& a, int n) {
    BitArray r(a.size());
    for (int i = 0; i + n < a.size(); i++) {
        r.set(i, bit(a, i + n));
    }
    return r;
}

}

TEST(Constructor, Default) {
    BitArray a;
    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(a.none());
    EXPECT_FALSE(a.any());
    EXPECT_EQ(a.count(), 0);
    EXPECT_EQ(a.to_string(), "");
}

TEST(Constructor, SizeAndValue) {
    BitArray a(8, 5);
    EXPECT_EQ(a.size(), 8);
    EXPECT_FALSE(a.empty());
    EXPECT_EQ(a.to_string(), "10100000");
    EXPECT_EQ(a.count(), 2);
}

TEST(Constructor, ValueIsZeroByDefault) {
    BitArray a(10);
    EXPECT_EQ(a.size(), 10);
    EXPECT_TRUE(a.none());
}

TEST(Constructor, ExtraHighBitsOfValueAreDropped) {
    BitArray a(3, 0xFF);
    EXPECT_EQ(a.to_string(), "111");
    EXPECT_EQ(a.count(), 3);
}

TEST(Constructor, ZeroBitsIgnoresValue) {
    BitArray a(0, 123);
    EXPECT_TRUE(a.empty());
    EXPECT_TRUE(a.none());
}

TEST(Constructor, NegativeSizeThrows) {
    EXPECT_THROW({ BitArray a(-1); }, std::invalid_argument);
}

TEST(Constructor, ExactlyOneWord) {
    BitArray a(W, ~0UL);
    EXPECT_EQ(a.count(), W);
    EXPECT_EQ(a.to_string(), ones(W));
}

TEST(Constructor, OneBitMoreThanOneWord) {
    BitArray a(W + 1, ~0UL);
    EXPECT_EQ(a.count(), W);
    EXPECT_EQ(a.to_string(), ones(W) + "0");
}

TEST(Constructor, TwoWordsOnlyFirstWordTakesValue) {
    BitArray a(2 * W, ~0UL);
    EXPECT_EQ(a.count(), W);
    EXPECT_EQ(a.to_string(), ones(W) + zeros(W));
}

TEST(Copy, CopyIsIndependent) {
    BitArray a(10, 5);
    BitArray b(a);
    EXPECT_TRUE(a == b);
    b.set(5);
    EXPECT_FALSE(bit(a, 5));
    EXPECT_TRUE(bit(b, 5));
}

TEST(Copy, CopyOfEmpty) {
    BitArray a;
    BitArray b(a);
    EXPECT_TRUE(b.empty());
}

TEST(Assign, BigToSmall) {
    BitArray a(3, 1);
    BitArray b(2 * W + 5);
    b.set();
    a = b;
    EXPECT_EQ(a.size(), 2 * W + 5);
    EXPECT_EQ(a.count(), 2 * W + 5);
    EXPECT_TRUE(a == b);
}

TEST(Assign, SmallToBig) {
    BitArray a(2 * W + 5);
    a.set();
    BitArray b(3, 5);
    a = b;
    EXPECT_EQ(a.to_string(), "101");
}

TEST(Assign, EmptyToNonEmpty) {
    BitArray a(10, 5);
    BitArray e;
    a = e;
    EXPECT_TRUE(a.empty());
}

TEST(Assign, SelfAssignment) {
    BitArray a(10, 5);
    BitArray& ref = a;
    a = ref;
    EXPECT_EQ(a.to_string(), "1010000000");
}

TEST(Assign, ResultIsIndependentCopy) {
    BitArray a(10, 5);
    BitArray b;
    b = a;
    b.reset();
    EXPECT_EQ(a.count(), 2);
}

TEST(Swap, ExchangesContents) {
    BitArray a(3, 1);
    BitArray b(10, 0x3FF);
    a.swap(b);
    EXPECT_EQ(a.size(), 10);
    EXPECT_EQ(a.count(), 10);
    EXPECT_EQ(b.to_string(), "100");
}

TEST(Swap, WithEmpty) {
    BitArray a(5, 3);
    BitArray e;
    a.swap(e);
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(e.to_string(), "11000");
}

TEST(Resize, GrowWithFalseInsideWord) {
    BitArray a(3, 5);
    a.resize(6);
    EXPECT_EQ(a.to_string(), "101000");
}

TEST(Resize, GrowWithTrueInsideWord) {
    BitArray a(3, 0);
    a.resize(6, true);
    EXPECT_EQ(a.to_string(), "000111");
}

TEST(Resize, GrowWithTrueAcrossWords) {
    BitArray a(3, 5);
    a.resize(W + 5, true);
    EXPECT_EQ(a.size(), W + 5);
    EXPECT_EQ(a.to_string(), "101" + ones(W + 2));
    EXPECT_EQ(a.count(), W + 4);
}

TEST(Resize, GrowFromEmptyWithTrue) {
    BitArray a;
    a.resize(5, true);
    EXPECT_EQ(a.to_string(), "11111");
}

TEST(Resize, SameSizeKeepsBits) {
    BitArray a(5, 1);
    a.resize(5, true);
    EXPECT_EQ(a.to_string(), "10000");
}

TEST(Resize, ShrinkClearsTail) {
    BitArray a(10);
    a.set();
    a.resize(4);
    EXPECT_EQ(a.to_string(), "1111");
    a.resize(10);
    EXPECT_EQ(a.to_string(), "1111000000");
}

TEST(Resize, ShrinkAcrossWords) {
    BitArray a(W + 10);
    a.set();
    a.resize(5);
    EXPECT_EQ(a.count(), 5);
    a.resize(W + 10);
    EXPECT_EQ(a.count(), 5);
    EXPECT_EQ(a.to_string(), ones(5) + zeros(W + 5));
}

TEST(Resize, ShrinkToWordBoundary) {
    BitArray a(W + 3);
    a.set();
    a.resize(W);
    EXPECT_EQ(a.count(), W);
    a.resize(W + 3);
    EXPECT_EQ(a.count(), W);
}

TEST(Resize, ToZero) {
    BitArray a(20, 7);
    a.resize(0);
    EXPECT_TRUE(a.empty());
    EXPECT_FALSE(a.any());
}

TEST(Resize, NegativeThrowsAndKeepsArray) {
    BitArray a(5, 3);
    EXPECT_THROW(a.resize(-1), std::invalid_argument);
    EXPECT_EQ(a.to_string(), "11000");
}

TEST(Clear, MakesArrayEmpty) {
    BitArray a(100);
    a.set();
    a.clear();
    EXPECT_TRUE(a.empty());
    EXPECT_EQ(a.size(), 0);
    EXPECT_EQ(a.to_string(), "");
}

TEST(Clear, ArrayIsUsableAfterClear) {
    BitArray a(100);
    a.clear();
    a.push_back(true);
    EXPECT_EQ(a.to_string(), "1");
}

TEST(Clear, ClearOfEmptyIsSafe) {
    BitArray a;
    a.clear();
    EXPECT_TRUE(a.empty());
}

TEST(PushBack, ToEmptyArray) {
    BitArray a;
    a.push_back(true);
    EXPECT_EQ(a.to_string(), "1");
    a.push_back(false);
    EXPECT_EQ(a.to_string(), "10");
}

TEST(PushBack, ManyBitsAcrossSeveralWordsAndReallocations) {
    BitArray a;
    const int n = 5 * W + 7;
    for (int i = 0; i < n; i++) {
        a.push_back(i % 3 == 0);
        EXPECT_EQ(a.size(), i + 1);
    }
    for (int i = 0; i < n; i++) {
        EXPECT_EQ(bit(a, i), i % 3 == 0) << "bit " << i;
    }
}

TEST(PushBack, AfterShrinkNewBitIsCorrect) {
    BitArray a(10);
    a.set();
    a.resize(3);
    a.push_back(false);
    EXPECT_EQ(a.to_string(), "1110");
}

TEST(Bitwise, AndOrXorSmall) {
    BitArray a(4, 0xC);
    BitArray b(4, 0xA);
    EXPECT_EQ((a & b).to_string(), "0001");
    EXPECT_EQ((a | b).to_string(), "0111");
    EXPECT_EQ((a ^ b).to_string(), "0110");
}

TEST(Bitwise, BinaryOperatorsDoNotChangeOperands) {
    BitArray a(4, 0xC);
    BitArray b(4, 0xA);
    BitArray r1 = a & b;
    BitArray r2 = a | b;
    BitArray r3 = a ^ b;
    (void)r1;
    (void)r2;
    (void)r3;
    EXPECT_EQ(a.to_string(), "0011");
    EXPECT_EQ(b.to_string(), "0101");
}

TEST(Bitwise, CompoundAssignmentsChangeLeftOperand) {
    BitArray a(4, 0xC);
    BitArray b(4, 0xA);

    BitArray x(a);
    x &= b;
    EXPECT_EQ(x.to_string(), "0001");

    BitArray y(a);
    y |= b;
    EXPECT_EQ(y.to_string(), "0111");

    BitArray z(a);
    z ^= b;
    EXPECT_EQ(z.to_string(), "0110");
}

TEST(Bitwise, CompoundAssignmentsReturnReferenceToSelf) {
    BitArray a(4), b(4);
    EXPECT_EQ(&(a &= b), &a);
    EXPECT_EQ(&(a |= b), &a);
    EXPECT_EQ(&(a ^= b), &a);
}

TEST(Bitwise, MultipleWords) {
    const int n = 2 * W + 5;
    BitArray a(n);
    a.set();
    BitArray b(n);
    for (int i = 0; i < n; i += 2) {
        b.set(i);
    }
    EXPECT_TRUE((a & b) == b);
    EXPECT_TRUE((a | b) == a);
    EXPECT_TRUE((a ^ b) == ~b);
}

TEST(Bitwise, EmptyArraysAreAllowed) {
    BitArray a, b;
    EXPECT_NO_THROW(a &= b);
    EXPECT_TRUE((a | b).empty());
}

TEST(Bitwise, DifferentSizesThrow) {
    BitArray a(4), b(8);
    EXPECT_THROW(a &= b, std::invalid_argument);
    EXPECT_THROW(a |= b, std::invalid_argument);
    EXPECT_THROW(a ^= b, std::invalid_argument);
    EXPECT_THROW(a & b, std::invalid_argument);
    EXPECT_THROW(a | b, std::invalid_argument);
    EXPECT_THROW(a ^ b, std::invalid_argument);
}

TEST(Bitwise, DifferentSizesLeaveArrayUnchanged) {
    BitArray a(4, 5);
    BitArray b(8);
    EXPECT_THROW(a &= b, std::invalid_argument);
    EXPECT_EQ(a.to_string(), "1010");
}

TEST(Shift, LeftMovesBitsToHigherIndices) {
    BitArray a(8, 5);
    EXPECT_EQ((a << 2).to_string(), "00101000");
}

TEST(Shift, RightMovesBitsToLowerIndices) {
    BitArray a(8, 5);
    EXPECT_EQ((a >> 1).to_string(), "01000000");
}

TEST(Shift, ByZeroChangesNothing) {
    BitArray a(70, 12345);
    EXPECT_TRUE((a << 0) == a);
    EXPECT_TRUE((a >> 0) == a);
}

TEST(Shift, ByLargeValueGivesZeros) {
    BitArray a(10);
    a.set();
    EXPECT_TRUE((a << 10).none());
    EXPECT_TRUE((a >> 10).none());
    EXPECT_TRUE((a << 1000).none());
    EXPECT_TRUE((a >> 1000).none());
    EXPECT_EQ((a << 10).size(), 10);
}

TEST(Shift, OnEmptyArray) {
    BitArray e;
    EXPECT_TRUE((e << 3).empty());
    EXPECT_TRUE((e >> 3).empty());
    EXPECT_TRUE((e << 0).empty());
}

TEST(Shift, NegativeThrows) {
    BitArray a(8, 5);
    EXPECT_THROW(a << -1, std::invalid_argument);
    EXPECT_THROW(a >> -1, std::invalid_argument);
    EXPECT_THROW(a <<= -1, std::invalid_argument);
    EXPECT_THROW(a >>= -1, std::invalid_argument);
    EXPECT_EQ(a.to_string(), "10100000");
}

TEST(Shift, BinaryOperatorsDoNotChangeOriginal) {
    BitArray a(8, 5);
    BitArray r1 = a << 2;
    BitArray r2 = a >> 1;
    (void)r1;
    (void)r2;
    EXPECT_EQ(a.to_string(), "10100000");
}

TEST(Shift, CompoundAssignmentsChangeArray) {
    BitArray a(8, 5);
    a <<= 2;
    EXPECT_EQ(a.to_string(), "00101000");
    a >>= 2;
    EXPECT_EQ(a.to_string(), "10100000");
}

TEST(Shift, CompoundAssignmentsReturnReferenceToSelf) {
    BitArray a(8, 5);
    EXPECT_EQ(&(a <<= 1), &a);
    EXPECT_EQ(&(a >>= 1), &a);
}

TEST(Shift, CarryBetweenWordsLeft) {
    BitArray a(2 * W);
    a.set(W - 1);
    BitArray r = a << 1;
    EXPECT_EQ(r.count(), 1);
    EXPECT_TRUE(bit(r, W));
}

TEST(Shift, CarryBetweenWordsRight) {
    BitArray a(2 * W);
    a.set(W);
    BitArray r = a >> 1;
    EXPECT_EQ(r.count(), 1);
    EXPECT_TRUE(bit(r, W - 1));
}

TEST(Shift, ByExactlyOneWord) {
    BitArray a(3 * W);
    a.set(5);
    BitArray l = a << W;
    EXPECT_EQ(l.count(), 1);
    EXPECT_TRUE(bit(l, W + 5));
    BitArray r = l >> W;
    EXPECT_TRUE(r == a);
}

TEST(Shift, BitsPushedOutOfArrayAreLostAndTailStaysClean) {
    BitArray a(10);
    a.set();
    BitArray r = a << 5;
    EXPECT_EQ(r.to_string(), "0000011111");
    EXPECT_EQ(r.count(), 5);
    EXPECT_TRUE(r == BitArray(10, 0x3E0));
}

TEST(Shift, RandomizedAgainstNaiveImplementation) {
    std::mt19937 rng(12345);
    for (int iter = 0; iter < 300; iter++) {
        int size = static_cast<int>(rng() % (3 * W + 1));
        BitArray a(size);
        for (int i = 0; i < size; i++) {
            a.set(i, (rng() & 1) != 0);
        }
        int n = static_cast<int>(rng() % (size + 3));
        EXPECT_TRUE((a << n) == naiveShl(a, n)) << "size=" << size << " n=" << n;
        EXPECT_TRUE((a >> n) == naiveShr(a, n)) << "size=" << size << " n=" << n;
    }
}

TEST(Set, SingleBit) {
    BitArray a(8);
    a.set(3);
    EXPECT_EQ(a.to_string(), "00010000");
    a.set(3, false);
    EXPECT_EQ(a.to_string(), "00000000");
    a.set(0, true);
    EXPECT_EQ(a.to_string(), "10000000");
}

TEST(Set, ReturnsReferenceToSelfSoCallsCanBeChained) {
    BitArray a(8);
    a.set(1).set(2).set(1, false);
    EXPECT_EQ(a.to_string(), "00100000");
    EXPECT_EQ(&a.set(0), &a);
}

TEST(Set, BitInSecondWord) {
    BitArray a(2 * W);
    a.set(W + 1);
    EXPECT_TRUE(bit(a, W + 1));
    EXPECT_EQ(a.count(), 1);
}

TEST(Set, BadIndexThrows) {
    BitArray a(8);
    EXPECT_THROW(a.set(-1), std::out_of_range);
    EXPECT_THROW(a.set(8), std::out_of_range);
    EXPECT_THROW(a.set(100, false), std::out_of_range);
    EXPECT_TRUE(a.none());
}

TEST(Set, AllBitsDoesNotTouchTail) {
    BitArray a(10);
    a.set();
    EXPECT_EQ(a.to_string(), ones(10));
    EXPECT_EQ(a.count(), 10);
}

TEST(Set, AllBitsAcrossWords) {
    BitArray a(2 * W + 3);
    a.set();
    EXPECT_EQ(a.count(), 2 * W + 3);
}

TEST(Set, AllBitsOnEmptyArray) {
    BitArray a;
    a.set();
    EXPECT_TRUE(a.empty());
}

TEST(Reset, SingleBit) {
    BitArray a(8);
    a.set();
    a.reset(2);
    EXPECT_EQ(a.to_string(), "11011111");
}

TEST(Reset, BadIndexThrows) {
    BitArray a(8);
    EXPECT_THROW(a.reset(-1), std::out_of_range);
    EXPECT_THROW(a.reset(8), std::out_of_range);
}

TEST(Reset, AllBits) {
    BitArray a(2 * W + 3);
    a.set();
    a.reset();
    EXPECT_TRUE(a.none());
    EXPECT_EQ(a.size(), 2 * W + 3);
}

TEST(Reset, ReturnsReferenceToSelf) {
    BitArray a(8);
    EXPECT_EQ(&a.reset(), &a);
    EXPECT_EQ(&a.reset(1), &a);
}

TEST(AnyNone, EmptyArray) {
    BitArray a;
    EXPECT_FALSE(a.any());
    EXPECT_TRUE(a.none());
}

TEST(AnyNone, AllZeros) {
    BitArray a(100);
    EXPECT_FALSE(a.any());
    EXPECT_TRUE(a.none());
}

TEST(AnyNone, BitInFirstWord) {
    BitArray a(100);
    a.set(0);
    EXPECT_TRUE(a.any());
    EXPECT_FALSE(a.none());
}

TEST(AnyNone, BitOnlyInSecondWord) {
    BitArray a(2 * W);
    a.set(W + 3);
    EXPECT_TRUE(a.any());
    EXPECT_FALSE(a.none());
}

TEST(Count, VariousArrays) {
    EXPECT_EQ(BitArray().count(), 0);
    EXPECT_EQ(BitArray(10).count(), 0);
    EXPECT_EQ(BitArray(8, 5).count(), 2);
    BitArray a(2 * W + 5);
    a.set();
    EXPECT_EQ(a.count(), 2 * W + 5);
    a.reset(W);
    EXPECT_EQ(a.count(), 2 * W + 4);
}

TEST(Not, InvertsAllBits) {
    BitArray a(8, 5);
    EXPECT_EQ((~a).to_string(), "01011111");
}

TEST(Not, DoesNotChangeOriginal) {
    BitArray a(8, 5);
    BitArray r = ~a;
    (void)r;
    EXPECT_EQ(a.to_string(), "10100000");
}

TEST(Not, TailStaysClean) {
    BitArray a(10);
    BitArray r = ~a;
    EXPECT_EQ(r.count(), 10);
    EXPECT_TRUE(r == BitArray(10).set());
}

TEST(Not, DoubleInversionGivesOriginal) {
    BitArray a(2 * W + 7, 12345);
    EXPECT_TRUE(~~a == a);
}

TEST(Not, EmptyArray) {
    BitArray a;
    EXPECT_TRUE((~a).empty());
}

TEST(Not, ExactWordSize) {
    BitArray a(W);
    EXPECT_EQ((~a).count(), W);
}

TEST(Access, ConstRead) {
    const BitArray a(8, 5);
    EXPECT_TRUE(a[0]);
    EXPECT_FALSE(a[1]);
    EXPECT_TRUE(a[2]);
}

TEST(Access, ProxyAssignBool) {
    BitArray a(8);
    a[3] = true;
    EXPECT_EQ(a.to_string(), "00010000");
    a[3] = false;
    EXPECT_EQ(a.to_string(), "00000000");
}

TEST(Access, ProxyReadsAsBool) {
    BitArray a(8, 5);
    bool b0 = a[0];
    bool b1 = a[1];
    EXPECT_TRUE(b0);
    EXPECT_FALSE(b1);
    EXPECT_TRUE(static_cast<bool>(a[2]));
}

TEST(Access, ProxyAssignFromAnotherProxyCopiesValue) {
    BitArray a(8, 1);
    a[1] = a[0];
    EXPECT_EQ(a.to_string(), "11000000");
    a[0] = a[5];
    EXPECT_EQ(a.to_string(), "01000000");
}

TEST(Access, ProxyFlip) {
    BitArray a(8);
    a[2].flip();
    EXPECT_TRUE(bit(a, 2));
    a[2].flip();
    EXPECT_FALSE(bit(a, 2));
}

TEST(Access, ProxyAssignmentChain) {
    BitArray a(8);
    a[1] = a[2] = true;
    EXPECT_EQ(a.to_string(), "01100000");
}

TEST(Access, BadIndexThrows) {
    BitArray a(8);
    const BitArray& c = a;
    EXPECT_THROW(c[-1], std::out_of_range);
    EXPECT_THROW(c[8], std::out_of_range);
    EXPECT_THROW(a[-1] = true, std::out_of_range);
    EXPECT_THROW(a[8] = true, std::out_of_range);
    EXPECT_THROW(a[100], std::out_of_range);
}

TEST(Access, AccessToEmptyArrayThrows) {
    BitArray a;
    EXPECT_THROW(a[0], std::out_of_range);
}

TEST(Info, SizeAndEmpty) {
    BitArray a;
    EXPECT_EQ(a.size(), 0);
    EXPECT_TRUE(a.empty());
    a.push_back(false);
    EXPECT_EQ(a.size(), 1);
    EXPECT_FALSE(a.empty());
}

TEST(ToString, FirstCharacterIsBitZero) {
    BitArray a(4, 1);
    EXPECT_EQ(a.to_string(), "1000");
}

TEST(Equality, EqualArrays) {
    BitArray a(10, 5), b(10, 5);
    EXPECT_TRUE(a == b);
    EXPECT_FALSE(a != b);
}

TEST(Equality, DifferentBits) {
    BitArray a(10, 5), b(10, 6);
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST(Equality, DifferentSizesWithSameBits) {
    BitArray a(10, 5), b(11, 5);
    EXPECT_FALSE(a == b);
    EXPECT_TRUE(a != b);
}

TEST(Equality, TwoEmptyArrays) {
    BitArray a, b;
    EXPECT_TRUE(a == b);
}

TEST(Equality, DifferentBitInSecondWord) {
    BitArray a(2 * W), b(2 * W);
    b.set(W + 1);
    EXPECT_TRUE(a != b);
}

TEST(Equality, ArrayAfterShrinkEqualsFreshArray) {
    BitArray a(100);
    a.set();
    a.resize(5);
    BitArray b(5);
    b.set();
    EXPECT_TRUE(a == b);
}

TEST(Equality, DifferentBufferCapacityDoesNotMatter) {
    BitArray a;
    for (int i = 0; i < 5; i++) {
        a.push_back(true);
    }
    BitArray b(5);
    b.set();
    EXPECT_TRUE(a == b);
}
