//
// Created by ilase on 12/3/26.
//

#ifndef SYNTHA_VOICE_H
#define SYNTHA_VOICE_H
#include <iostream>
#include <numbers>
#include <cmath>

constexpr int sample_rate = 48'000;


enum class Stage {
    Idle, Attack, Decay, Sustain, Release
};

struct Adsr {
    Stage stage = Stage::Idle;
    double level = 0.0;
    ///
    double attack = 0.001;
    double decay = 0.04;
    double sustain = 0.6;
    double release = 0.07;
    ///
    double release_step = 0.0;
    void noteOn() {
        stage = Stage::Attack;
    }
    void noteOff() {
        release_step = level / (release * sample_rate);
        stage = Stage::Release;
    }
    double nextSample() {
        switch (stage) {
            case Stage::Idle:
                level = 0.0;
                break;
            case Stage::Attack:
                level += 1.0 / (attack * sample_rate);
                if (level >= 1.0) {
                    level = 1.0;
                    stage = Stage::Decay;
                }
                break;
            case Stage::Decay:
                level -= (1.0 - sustain) / (decay * sample_rate);
                if (level <= sustain) {
                    level = sustain;
                    stage = Stage::Sustain;
                }
                break;
            case Stage::Sustain:
                level = sustain;
                break;
            case Stage::Release:
                level -= release_step;
                if (level <=0.0) {
                    level = 0.0;
                    stage = Stage::Idle;
                }
                break;
        }
        return level;
    }
};


struct Voice {
    double freq = 440.0;
    double phase = 0.0;
    bool held = false;
    Adsr envelope;
    double nextSample() {
        const double modulation = 4 - (3 / 2) * phase / sample_rate;
        const double gain = envelope.nextSample();
        const double sample = gain * std::sin(phase * modulation);
        const double step = 2.0 * std::numbers::pi * freq / sample_rate;
        phase += step;
        if (phase >= 2.0 * std::numbers::pi) {
            phase -= 2.0 * std::numbers::pi;
        }
        return sample;;
    }
    void noteOn() {
        if (held) {
            return;
        }
        held = true;
        if (envelope.stage == Stage::Idle) {
            phase = 0.0;
        }
        envelope.noteOn();
    }
    void noteOff() {
        if (!held) {
            return;
        }
        held = false;
        envelope.noteOff();
    }
};


#endif //SYNTHA_VOICE_H
