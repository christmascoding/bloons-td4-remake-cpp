#include "StateMachine.hpp"
#include <stdexcept>
#include <iostream>

void StateMachine::addState(StateRef newState, bool isReplacing) {
    if (!newState) {
        std::cerr << "StateMachine::addState – null state provided" << std::endl;
        return;
    }
    _isAdding = true;
    _isReplacing = isReplacing;
    _newState = std::move(newState);
}

void StateMachine::removeState() {
    _removeCount++;
}

void StateMachine::processStateChanges() {
    // Process multiple state removals
    while (_removeCount > 0 && !_states.empty()) {
        _states.pop();
        _removeCount--;
        if (!_states.empty()) {
            try {
                _states.top()->resume();
            } catch (const std::exception& e) {
                std::cerr << "StateMachine: Exception in resume(): " << e.what() << std::endl;
            } catch (...) {
                std::cerr << "StateMachine: Unknown exception in resume()" << std::endl;
            }
        }
    }

    if (_isAdding) {
        if (!_states.empty()) {
            if (_isReplacing) {
                _states.pop();
            } else {
                try {
                    _states.top()->pause();
                } catch (const std::exception& e) {
                    std::cerr << "StateMachine: Exception in pause(): " << e.what() << std::endl;
                } catch (...) {
                    std::cerr << "StateMachine: Unknown exception in pause()" << std::endl;
                }
            }
        }

        _states.push(std::move(_newState));
        try {
            _states.top()->init();
        } catch (const std::exception& e) {
            std::cerr << "StateMachine: Exception in init(): " << e.what() << std::endl;
            // Remove the failed state to prevent further crashes
            _states.pop();
        } catch (...) {
            std::cerr << "StateMachine: Unknown exception in init()" << std::endl;
            _states.pop();
        }
        _isAdding = false;
    }
}

StateRef& StateMachine::getActiveState() {
    if (_states.empty()) {
        throw std::out_of_range("No active state in state machine");
    }
    return _states.top();
}