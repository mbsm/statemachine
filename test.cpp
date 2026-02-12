#include "stateMachine.hpp"
#include <iostream>

// Define states
enum MotionState
{
    IDLE,
    MOVING,
    STOPPED,
    ESTOP
};

// Define events
enum MotionEvent
{
    START,
    STOP,
    RESET,
    EMERGENCY_STOP
};

void setupStateMachine(StateMachine<MotionState, MotionEvent>& sm)
{
    // Add states
    sm.addState(IDLE);
    sm.addState(MOVING);
    sm.addState(STOPPED);
    sm.addState(ESTOP);

    // Add transitions
    sm.addEventTransition(IDLE, MOVING, START);
    sm.addEventTransition(MOVING, STOPPED, STOP);
    sm.addEventTransition(STOPPED, IDLE, RESET);
    sm.addEventTransition(MOVING, ESTOP, EMERGENCY_STOP);
    sm.addEventTransition(STOPPED, ESTOP, EMERGENCY_STOP);
    sm.addEventTransition(IDLE, ESTOP, EMERGENCY_STOP);
    sm.addEventTransition(ESTOP, IDLE, RESET);

    // Set initial state
    sm.setInitialState(IDLE);
}

void printState(const MotionState& state)
{
    switch (state)
    {
    case IDLE:
        std::cout << "State: IDLE" << std::endl;
        break;
    case MOVING:
        std::cout << "State: MOVING" << std::endl;
        break;
    case STOPPED:
        std::cout << "State: STOPPED" << std::endl;
        break;
    case ESTOP:
        std::cout << "State: ESTOP" << std::endl;
        break;
    default:
        std::cout << "Unknown State" << std::endl;
        break;
    }
}

int main()
{
    StateMachine<MotionState, MotionEvent> sm;
    setupStateMachine(sm);

    printState(sm.getCurrentState());

    sm.processEvent(START);
    printState(sm.getCurrentState());

    sm.processEvent(STOP);
    printState(sm.getCurrentState());

    sm.processEvent(RESET);
    printState(sm.getCurrentState());

    sm.processEvent(START);
    printState(sm.getCurrentState());

    sm.processEvent(EMERGENCY_STOP);
    printState(sm.getCurrentState());

    sm.processEvent(RESET);
    printState(sm.getCurrentState());

    return 0;
}