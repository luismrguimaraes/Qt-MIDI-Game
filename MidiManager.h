#ifndef MIDIMANAGER_H
#define MIDIMANAGER_H

#include <QObject>
#include <QQmlEngine>

#include <RtMidi.h>

class MidiManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit MidiManager(QObject *parent = nullptr);
    ~MidiManager();

private:
    RtMidiIn _midiIn;

};

#endif // MIDIMANAGER_H
