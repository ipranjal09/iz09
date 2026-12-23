#pragma once

#include <Arduino.h>
#include "Transition.h"

enum BehaviourState {

    ACTIVE,
    EXPLORING,
    BORED,
    ATTENTION,
    TIRED,
    ASLEEP
};

static BehaviourState behaviour = ACTIVE;

static unsigned long lastBehaviourChange = 0;

static unsigned long behaviourInterval = 5000;

static bool manualMode = false;
inline BehaviourState getBehaviour(
    unsigned long inactiveTime
) {

    if (inactiveTime < 15000)
        return ACTIVE;

    else if (inactiveTime < 30000)
        return EXPLORING;

    else if (inactiveTime < 45000)
        return BORED;

    else if (inactiveTime < 60000)
        return ATTENTION;

    else if (inactiveTime < 90000)
        return TIRED;

    else
        return ASLEEP;
}
inline Emotion chooseEmotion(
    BehaviourState state
) {

    int chance = random(100);

    switch (state) {

        case ACTIVE:

            if (chance < 70)
                return NORMAL;

            if (chance < 90)
                return HAPPY;

            return EXCITED;

        case EXPLORING:

            if (chance < 45)
                return CURIOUS;

            if (chance < 75)
                return NORMAL;

            return CONFUSED;

        case BORED:

            if (chance < 40)
                return SUSPICIOUS;

            if (chance < 75)
                return SAD;

            return NORMAL;

        case ATTENTION:

            if (chance < 60)
                return SAD;

            if (chance < 85)
                return CONFUSED;

            return CRYING;

        case TIRED:

            if (chance < 80)
                return SLEEPY;

            return NORMAL;

        case ASLEEP:

            return SLEEPING;

        default:

            return NORMAL;
    }
}
inline void updateBehaviour(
    unsigned long now,
    unsigned long lastInteraction
) {

    if (manualMode) return;

    if (transitionState != IDLE) return;

    unsigned long inactiveTime =
        now - lastInteraction;

    BehaviourState newBehaviour =
        getBehaviour(inactiveTime);

    bool stateChanged =
        newBehaviour != behaviour;

    behaviour = newBehaviour;

    if (stateChanged ||
        now - lastBehaviourChange >=
        behaviourInterval) {

        Emotion next =
            chooseEmotion(behaviour);

        if (next != targetEmotion) {

            startTransition(next);
        }

        lastBehaviourChange = now;

        behaviourInterval =
            random(4000, 8001);

        Serial.print("Behaviour: ");
        Serial.print((int)behaviour);

        Serial.print(" | Emotion: ");
        Serial.println((int)next);
    }
}