#include <QCoreApplication>
#include <QQmlApplicationEngine>
#include <QDebug>
#include <fstream>
#include <numbers>
#include <cmath>
#include <QAudioSink>
#include <QTimer>
#include <QBuffer>
#include <termios.h>
#include <unistd.h>
#include <QIODevice>
#include <cstring>
#include <QKeyEvent>
#include <QWindow>
#include <QGuiApplication>
#include <array>
#include <unordered_map>
#include <string_view>
#include <mutex>
#include <QQmlContext>
///
#include "Notes.h"
#include "Voice.h"
#include "SDevice.h"
#include <QVariantMap>
///










int main(int argc, char *argv[]) {
    QGuiApplication app(argc, argv);


    SDevice generator;
    generator.voices[0].freq = note_frequencies.at("C4");
    generator.voices[1].freq = note_frequencies.at("D4");
    generator.voices[2].freq = note_frequencies.at("E4");
    generator.voices[3].freq = note_frequencies.at("F4");
    generator.voices[4].freq = note_frequencies.at("G4");
    generator.voices[5].freq = note_frequencies.at("A4");
    generator.voices[6].freq = note_frequencies.at("H4");
    generator.voices[7].freq = note_frequencies.at("C5");
    generator.voices[8].freq = note_frequencies.at("C#4");
    generator.voices[9].freq = note_frequencies.at("D#4");
    generator.voices[10].freq = note_frequencies.at("F#4");
    generator.voices[11].freq = note_frequencies.at("G#4");
    generator.voices[12].freq = note_frequencies.at("A#4");






    QAudioFormat format;
    format.setSampleRate(sample_rate);
    format.setChannelCount(2);
    format.setSampleFormat(QAudioFormat::Int16);

    QAudioSink audio_s(format);

    generator.open(QIODevice::ReadOnly);

    audio_s.start(&generator);


    QQmlApplicationEngine engine;
    engine.rootContext()->setContextProperty("synth", &generator);


    QVariantList bindings;

    for (auto note : note_order) {
        for (const auto& [key, bound_note] : note_keys) {
            if (bound_note !=note) continue;
            bindings.append(QVariantMap{
                {"key_label", QString(QChar::fromLatin1(key).toUpper())},
                {"note_label", QString::fromUtf8(note.data(), note.size())},
                {"sharp", note.find('#') != std::string::npos},
            });
        }
    }
    engine.rootContext()->setContextProperty("key_bindings", bindings);

    engine.load(QUrl(QStringLiteral("qrc:/qt/qml/Synth/Main.qml")));
    if (engine.rootObjects().isEmpty()) {
        qCritical() << "failed to load main window";
        return -1;
    }


    qInfo() << "click on window";
    return QGuiApplication::exec();
}





// constexpr int sample_count = sample_rate / 4;
// double freq = note_frequencies.at("A4");
// double ampl = 50.5;
// double step = 2.0 * std::numbers::pi * freq / sample_rate;
//
// std::ofstream out("Atone.pcm", std::ios::binary);
// if (!out) return 1;
//
// for (int i = 1; i < sample_rate; ++i) {
//     auto sample = static_cast<std::int16_t>(sample_rate * 50 * std::sin(i * step)  / std::pow((i ) , 0.7));
//     printf("%d ", sample);
//     auto bits = static_cast<std::uint16_t>(sample);
//     out.put(static_cast<char>(bits & 0xff));
//     out.put(static_cast<char>(bits >> 8));