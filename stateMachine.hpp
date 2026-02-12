#ifndef STATEMACHINE_HPP
#define STATEMACHINE_HPP

/**
 * @brief A generic state machine template class.
 * 
 * @tparam State The type representing the states.
 * @tparam Event The type representing the events.
 */
template <typename State, typename Event>
class StateMachine
{
public:
    static const int MAX_STATES = 10; ///< Maximum number of states.
    static const int MAX_TRANSITIONS = 20; ///< Maximum number of event-based transitions.
    static const int MAX_ITERATION_TRANSITIONS = 10; ///< Maximum number of iteration-based transitions.

    /**
     * @brief Structure representing a transition between states triggered by an event.
     */
    struct Transition
    {
        State from;
        State to;
        Event event;
    };

    /**
     * @brief Structure representing a transition between states based on iterations.
     */
    struct IterationTransition
    {
        State from;
        State to;
        int iterations;
    };

    /**
     * @brief Constructs a new StateMachine object.
     */
    StateMachine() : currentState(), numStates(0), numTransitions(0), numIterationTransitions(0), iterationCounter(0) {}

    /**
     * @brief Adds a state to the state machine.
     * 
     * @param state The state to add.
     */
    inline void addState(const State& state)
    {
        if (numStates < MAX_STATES)
        {
            states[numStates++] = state;
        }
    }

    /**
     * @brief Adds an event-based transition to the state machine.
     * 
     * @param from The state from which the transition starts.
     * @param to The state to which the transition goes.
     * @param event The event triggering the transition.
     */
    inline void addEventTransition(const State& from, const State& to, const Event& event)
    {
        if (numTransitions < MAX_TRANSITIONS)
        {
            transitions[numTransitions++] = {from, to, event};
        }
    }

    /**
     * @brief Adds an iteration-based transition to the state machine.
     * 
     * @param from The state from which the transition starts.
     * @param to   The state to which the transition goes.
     * @param iterations The number of iterations before the transition occurs.
     */
    inline void addIterationTransition(const State& from, const State& to, int iterations)
    {
        if (numIterationTransitions < MAX_ITERATION_TRANSITIONS)
        {
            iterationTransitions[numIterationTransitions++] = {from, to, iterations};
        }
    }

    /**
     * @brief Sets the initial state of the state machine.
     * 
     * @param state The initial state.
     */
    inline void setInitialState(const State& state)
    {
        currentState = state;
        iterationCounter = 0;
    }

    /**
     * @brief Processes an event and transitions the state machine if applicable.
     * 
     * @param event The event to process.
     */
    void processEvent(const Event& event)
    {
        if (!handleEventTransitions(event))
        {
            handleIterationTransitions();
        }
    }

    /**
     * @brief Gets the current state of the state machine.
     * 
     * @return const State& The current state.
     */
    inline const State& getCurrentState() const
    {
        return currentState;
    }

private:
    /**
     * @brief Handles event-based transitions.
     * 
     * @param event The event to handle.
     * @return true If a transition occurred.
     * @return false If no transition occurred.
     */
    bool handleEventTransitions(const Event& event)
    {
        for (int i = 0; i < numTransitions; ++i)
        {
            if (transitions[i].from == currentState && transitions[i].event == event)
            {
                currentState = transitions[i].to;
                iterationCounter = 0;
                return true;
            }
        }
        return false;
    }

    /**
     * @brief Handles iteration-based transitions.
     */
    void handleIterationTransitions()
    {
        for (int i = 0; i < numIterationTransitions; ++i)
        {
            if (iterationTransitions[i].from == currentState)
            {
                if (++iterationCounter >= iterationTransitions[i].iterations)
                {
                    currentState = iterationTransitions[i].to;
                    iterationCounter = 0;
                    return;
                }
            }
        }
    }

    State currentState;
    State states[MAX_STATES];
    Transition transitions[MAX_TRANSITIONS];
    IterationTransition iterationTransitions[MAX_ITERATION_TRANSITIONS];
    
    int numStates;
    int numTransitions;
    int numIterationTransitions;
    int iterationCounter;
};

#endif // STATEMACHINE_HPP