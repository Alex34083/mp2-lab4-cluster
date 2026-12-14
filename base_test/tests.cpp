#include <gtest/gtest.h>
#include "cluster.h"
TEST(Queue, InitiallyEmpty) { TQueue<int> q(2); EXPECT_TRUE(q.IsEmpty()); EXPECT_EQ(0u,q.Size()); }
TEST(Queue, FIFO) { TQueue<int> q(2); q.Push(1); q.Push(2); EXPECT_EQ(1,q.Front()); EXPECT_EQ(1,q.Pop()); q.Push(3); EXPECT_EQ(2,q.Pop()); EXPECT_EQ(3,q.Pop()); EXPECT_TRUE(q.IsEmpty()); }
TEST(Queue, Overflow) { TQueue<int> q(1); q.Push(1); EXPECT_TRUE(q.IsFull()); EXPECT_THROW(q.Push(2),std::overflow_error); }
TEST(Queue, Underflow) { TQueue<int> q(1); EXPECT_THROW(q.Pop(),std::underflow_error); EXPECT_THROW(q.Front(),std::underflow_error); }
TEST(Queue, InvalidCapacity) { EXPECT_THROW(TQueue<int>(0),std::invalid_argument); }
TEST(Cluster, InvalidInput) { EXPECT_THROW(Simulate(9,1,5,1,1),std::invalid_argument); EXPECT_THROW(Simulate(10,65,5,1,1),std::invalid_argument); EXPECT_THROW(Simulate(10,1,4,1,1),std::invalid_argument); EXPECT_THROW(Simulate(10,1,5,0,1),std::invalid_argument); }
TEST(Cluster, Conservation) { auto s=Simulate(1000,4,5,1,42); EXPECT_EQ(1000,s.arrived); EXPECT_EQ(s.arrived,s.rejected+s.completed+s.queued+s.running); EXPECT_LE(s.queued,5); EXPECT_GT(s.rejected,0); }
TEST(Cluster, Bounds) { auto s=Simulate(100,8,10,0.5,42); EXPECT_GE(s.utilization,0); EXPECT_LE(s.utilization,100); EXPECT_GE(s.idle,0); EXPECT_LE(s.idle,100); }
TEST(Cluster, AlwaysArrives) { EXPECT_EQ(10,Simulate(10,1,5,1,42).arrived); }
