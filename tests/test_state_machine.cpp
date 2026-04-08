#include <gtest/gtest.h>
#include "StateMachine.hpp"
#include "State.hpp"
#include <stdexcept>

// ============================================================
//  Minimal stub State for testing
// ============================================================

struct MockState : public State {
    bool initCalled   = false;
    bool pauseCalled  = false;
    bool resumeCalled = false;
    int  id;

    explicit MockState(int id = 0) : id(id) {}

    void init()          override { initCalled  = true; }
    void handleInput()   override {}
    void update(float)   override {}
    void draw(float)     override {}
    void pause()         override { pauseCalled  = true; }
    void resume()        override { resumeCalled = true; }
};

// Helper: create a unique_ptr to a MockState and also keep a raw pointer
static std::pair<StateRef, MockState*> makeMock(int id = 0) {
    auto ptr = std::make_unique<MockState>(id);
    MockState* raw = ptr.get();
    return {std::move(ptr), raw};
}

// ============================================================
//  Tests
// ============================================================

TEST(StateMachineTest, InitiallyEmpty) {
    StateMachine sm;
    EXPECT_FALSE(sm.hasActiveState());
}

TEST(StateMachineTest, GetActiveStateThrowsWhenEmpty) {
    StateMachine sm;
    EXPECT_THROW(sm.getActiveState(), std::out_of_range);
}

TEST(StateMachineTest, ChangesAreDeferredUntilProcess) {
    StateMachine sm;
    auto [s1, raw1] = makeMock(1);
    sm.addState(std::move(s1), false);

    // State not yet active — changes are deferred
    EXPECT_FALSE(sm.hasActiveState());

    sm.processStateChanges();
    EXPECT_TRUE(sm.hasActiveState());
}

TEST(StateMachineTest, PushedStateReceivesInit) {
    StateMachine sm;
    auto [s1, raw1] = makeMock(1);
    sm.addState(std::move(s1), false);
    sm.processStateChanges();
    EXPECT_TRUE(raw1->initCalled);
}

TEST(StateMachineTest, PushTwoStatesBothPresent) {
    StateMachine sm;
    auto [s1, raw1] = makeMock(1);
    auto [s2, raw2] = makeMock(2);

    sm.addState(std::move(s1), false);
    sm.processStateChanges();

    sm.addState(std::move(s2), false);
    sm.processStateChanges();

    // Top of stack is s2
    MockState* top = dynamic_cast<MockState*>(sm.getActiveState().get());
    ASSERT_NE(top, nullptr);
    EXPECT_EQ(top->id, 2);

    // s1 was paused when s2 was pushed
    EXPECT_TRUE(raw1->pauseCalled);
    EXPECT_TRUE(raw2->initCalled);
}

TEST(StateMachineTest, ReplaceStateSwapsTop) {
    StateMachine sm;
    auto [s1, raw1] = makeMock(1);
    auto [s2, raw2] = makeMock(2);

    sm.addState(std::move(s1), false);
    sm.processStateChanges();

    // Replace (isReplacing = true)
    sm.addState(std::move(s2), true);
    sm.processStateChanges();

    MockState* top = dynamic_cast<MockState*>(sm.getActiveState().get());
    ASSERT_NE(top, nullptr);
    EXPECT_EQ(top->id, 2);
    // s1 is gone — s2 replaced it, so no pause on s1
    EXPECT_FALSE(raw1->pauseCalled);
    EXPECT_TRUE(raw2->initCalled);
}

TEST(StateMachineTest, RemoveStateRestoresPrevious) {
    StateMachine sm;
    auto [s1, raw1] = makeMock(1);
    auto [s2, raw2] = makeMock(2);

    sm.addState(std::move(s1), false);
    sm.processStateChanges();

    sm.addState(std::move(s2), false);
    sm.processStateChanges();

    // Now remove s2
    sm.removeState();
    sm.processStateChanges();

    // s1 should be back on top and have been resumed
    EXPECT_TRUE(sm.hasActiveState());
    EXPECT_TRUE(raw1->resumeCalled);
}

TEST(StateMachineTest, RemoveLastStateLeavesEmpty) {
    StateMachine sm;
    auto [s1, raw1] = makeMock(1);

    sm.addState(std::move(s1), false);
    sm.processStateChanges();
    EXPECT_TRUE(sm.hasActiveState());

    sm.removeState();
    sm.processStateChanges();
    EXPECT_FALSE(sm.hasActiveState());
}

TEST(StateMachineTest, MultipleRemovesBeforeProcessHandledSafely) {
    StateMachine sm;
    auto [s1, raw1] = makeMock(1);
    auto [s2, raw2] = makeMock(2);

    sm.addState(std::move(s1), false);
    sm.processStateChanges();
    sm.addState(std::move(s2), false);
    sm.processStateChanges();

    // Request two removes before processing
    sm.removeState();
    sm.removeState();
    sm.processStateChanges();

    // Both states removed
    EXPECT_FALSE(sm.hasActiveState());
}

TEST(StateMachineTest, NullStateIsIgnored) {
    StateMachine sm;
    // addState with null should not crash and leave sm empty
    sm.addState(nullptr, false);
    sm.processStateChanges();
    EXPECT_FALSE(sm.hasActiveState());
}
