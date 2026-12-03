//
// Created by ilase on 12/3/26.
//

#ifndef SYNTHA_NOTES_H
#define SYNTHA_NOTES_H
#include <string_view>
#include <unordered_map>

const std::unordered_map<std::string_view, double> note_frequencies = {
    {"C4", 261.63},
    {"C#4", 277.18},
    {"D4", 293.66},
    {"D#4", 311.13},
    {"E4", 329.63},
    {"F4", 349.23},
    {"F#4", 369.99},
    {"G4", 392.00},
    {"G#4", 415.30},
    {"A4", 440.0},
    {"A#4", 466.16},
    {"H4", 493.88},
    {"C5", 523.26}
};



const std::unordered_map<char, std::string_view> note_keys = {
    {'a', "C4"},
    {'w', "C#4"},
    {'s', "D4"},
    {'e', "D#4"},
    {'d', "E4"},
    {'f', "F4"},
    {'t', "F#4"},
    {'g', "G4"},
    {'y', "G#4"},
    {'h', "A4"},
    {'u', "A#4"},
    {'j', "H4"},
    {'k', "C5"},
};

constexpr std::array<std::string_view, 13> note_order = {
    "C4", "C#4", "D4", "D#4", "E4", "F4", "F#4",
    "G4", "G#4", "A4", "A#4", "H4", "C5"
};

#endif //SYNTHA_NOTES_H
