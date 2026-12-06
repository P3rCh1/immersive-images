#include <gtest/gtest.h>

#include "utils/mouse_tracker.hpp"

TEST(MouseTrackerTest, InitiallyEmpty) {
    utils::MouseTracker tracker;

    EXPECT_EQ(tracker.size(), 0u);
}

TEST(MouseTrackerTest, EmptyTrackerReturnsDefaultSeed) {
    utils::MouseTracker tracker;

    EXPECT_EQ(tracker.getSeed(), 12345u);
}

TEST(MouseTrackerTest, AddPointIncreasesSize) {
    utils::MouseTracker tracker;

    tracker.addPoint(10, 20);

    EXPECT_EQ(tracker.size(), 1u);
}

TEST(MouseTrackerTest, AddMultiplePoints) {
    utils::MouseTracker tracker;

    tracker.addPoint(10, 20);
    tracker.addPoint(30, 40);
    tracker.addPoint(50, 60);

    EXPECT_EQ(tracker.size(), 3u);
}

TEST(MouseTrackerTest, IgnoresConsecutiveDuplicates) {
    utils::MouseTracker tracker;

    tracker.addPoint(10, 20);
    tracker.addPoint(10, 20);
    tracker.addPoint(10, 20);

    EXPECT_EQ(tracker.size(), 1u);
}

TEST(MouseTrackerTest, AllowsNonConsecutiveDuplicates) {
    utils::MouseTracker tracker;

    tracker.addPoint(10, 20);
    tracker.addPoint(30, 40);
    tracker.addPoint(10, 20);

    EXPECT_EQ(tracker.size(), 3u);
}

TEST(MouseTrackerTest, ReachesMaximumCapacity) {
    utils::MouseTracker tracker;

    for (int i = 0; i < 500; ++i) {
        tracker.addPoint(i, i);
    }

    EXPECT_EQ(tracker.size(), 500u);
}

TEST(MouseTrackerTest, DoesNotExceedMaximumCapacity) {
    utils::MouseTracker tracker;

    for (int i = 0; i < 1000; ++i) {
        tracker.addPoint(i, i);
    }

    EXPECT_EQ(tracker.size(), 500u);
}

TEST(MouseTrackerTest, RemovesOldestPoint) {
    utils::MouseTracker tracker;
    utils::MouseTracker expected;

    for (int i = 0; i <= 500; ++i) {
        tracker.addPoint(i, i);
    }

    for (int i = 1; i <= 500; ++i) {
        expected.addPoint(i, i);
    }

    EXPECT_EQ(tracker.size(), 500u);
    EXPECT_EQ(tracker.getSeed(), expected.getSeed());
}

TEST(MouseTrackerTest, ClearResetsState) {
    utils::MouseTracker tracker;

    tracker.addPoint(10, 20);
    tracker.addPoint(30, 40);

    tracker.clear();

    EXPECT_EQ(tracker.size(), 0u);
    EXPECT_EQ(tracker.getSeed(), 12345u);
}

TEST(MouseTrackerTest, SamePointsProduceSameSeed) {
    utils::MouseTracker first;
    utils::MouseTracker second;

    first.addPoint(10, 20);
    first.addPoint(30, 40);

    second.addPoint(10, 20);
    second.addPoint(30, 40);

    EXPECT_EQ(first.getSeed(), second.getSeed());
}

TEST(MouseTrackerTest, DifferentPointsProduceDifferentSeeds) {
    utils::MouseTracker first;
    utils::MouseTracker second;

    first.addPoint(10, 20);
    second.addPoint(30, 40);

    EXPECT_NE(first.getSeed(), second.getSeed());
}

TEST(MouseTrackerTest, PointOrderAffectsSeed) {
    utils::MouseTracker first;
    utils::MouseTracker second;

    first.addPoint(10, 20);
    first.addPoint(30, 40);

    second.addPoint(30, 40);
    second.addPoint(10, 20);

    EXPECT_NE(first.getSeed(), second.getSeed());
}

TEST(MouseTrackerTest, HandlesNegativeCoordinates) {
    utils::MouseTracker first;
    utils::MouseTracker second;

    first.addPoint(-10, -20);
    second.addPoint(-10, -20);

    EXPECT_EQ(first.size(), 1u);
    EXPECT_EQ(first.getSeed(), second.getSeed());
}

TEST(MouseTrackerTest, SeedIsNonZero) {
    utils::MouseTracker tracker;

    for (int i = 0; i < 500; ++i) {
        tracker.addPoint(i, i * 2);

        EXPECT_NE(tracker.getSeed(), 0u);
    }
}

