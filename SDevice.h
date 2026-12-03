//
// Created by ilase on 12/3/26.
//

#ifndef SYNTHA_SDEVICE_H
#define SYNTHA_SDEVICE_H
#include <QVariantList>
#include <QIODevice>
#include <mutex>

#include "Voice.h"



    class SDevice : public QIODevice {
        Q_OBJECT
    public:

        std::array<Voice, 13> voices{};
        explicit SDevice(QObject *parent = nullptr) : QIODevice(parent) {};
        bool isSequential() const override { return true; }
        qint64 bytesAvailable() const override {
            return 4096 + QIODevice::bytesAvailable();
        }
        Q_INVOKABLE QVariantList getMixedValue() {
            std::lock_guard lock(voices_mutex);
            QVariantList samples;
            samples.reserve(static_cast<qsizetype>(waveform.size()));
            for (std::size_t i = 0; i < waveform.size(); ++i) {
                const auto index = (waveform_write_index + i) % waveform.size();
                samples.append(static_cast<double>(waveform[index]));
            }
            return samples;
        }
        Q_INVOKABLE void noteOn(int index) {
            if (index < 0 || index >= static_cast<int>(voices.size())) {
                return;
            }
            std::lock_guard<std::mutex> lock(voices_mutex);
            voices[index].noteOn();
        }
        Q_INVOKABLE void noteOff(int index) {
            if (index < 0 || index >= static_cast<int>(voices.size())) {
                return;
            }
            std::lock_guard<std::mutex> lock(voices_mutex);
            voices[index].noteOff();
        }
        Q_INVOKABLE void allNotesOff() {
            std::lock_guard<std::mutex> lock(voices_mutex);
            for (Voice& voice : voices) {
                voice.noteOff();
            }
        }
    protected:
        qint64 readData(char *data, qint64 max_size) override {
            std::lock_guard<std::mutex> lock(voices_mutex);
            constexpr qint64 frame_bytes = 2 * sizeof(qint16);
            const qint64 frame_count = max_size / frame_bytes;

            for (qint64 i =0; i < frame_count; ++i) {
                double mixed = 0.0;
                for (Voice& voice : voices) {
                    mixed += voice.nextSample();
                }
                const double wave = 3000.0 * mixed;

                waveform[waveform_write_index] = static_cast<float>(mixed);
                waveform_write_index = (waveform_write_index + 1) % waveform.size();

                const qint16 frame[2] = {
                    static_cast<qint16>(wave),
                    static_cast<qint16>(wave * 0.25),
                };
                std::memcpy(
                    data + i * frame_bytes,
                    frame,
                    sizeof(frame)
                    );
            };

            return frame_bytes * frame_count;
        }
        qint64 writeData(const char *data, qint64 len) override {
            return -1;
        }
    private:
        std::mutex voices_mutex;
        std::array<float, 4096> waveform{};
        std::size_t waveform_write_index = 0;
    };



#endif //SYNTHA_SDEVICE_H
