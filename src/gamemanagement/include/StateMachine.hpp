#pragma once

#include <stack>
#include <memory>
#include "State.hpp"

/**
 * @class StateMachine
 * @brief Manages state transitions and active state
 *
 * Uses a stack-based state management system allowing for:
 * - Pausing states when new states are pushed
 * - Resuming states when states are popped
 * - Clean state transitions
 */
class StateMachine {
public:
    /**
     * @brief Add a new state to the stack
     * @param newState The state to add
     * @param isReplacing If true, replaces the current state instead of pushing on top
     */
    void addState(StateRef newState, bool isReplacing = true);

    /**
     * @brief Remove the active state from the stack
     */
    void removeState();

    /**
     * @brief Process pending state changes
     * Should be called once per frame before updates
     */
    void processStateChanges();

    /**
     * @brief Get reference to the active state
     * @return StateRef to the current top state
     * @throws std::out_of_range if no state is active
     */
    StateRef& getActiveState();

    /**
     * @brief Check if there are any active states
     * @return true if state stack is not empty
     */
    bool hasActiveState() const { return !_states.empty(); }

private:
    std::stack<StateRef> _states;
    StateRef _newState;
    bool _isAdding = false;
    bool _isReplacing = false;
    int _removeCount = 0;  // Support removing multiple states per frame
};
