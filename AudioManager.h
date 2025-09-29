#ifndef AUDIOMANAGER_H
#define AUDIOMANAGER_H

#include <QObject>
#include <QQmlEngine>
#include <RtAudio.h>

class Controller;
class AudioManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit AudioManager(QObject *parent = nullptr);
    ~AudioManager();

private:
    RtAudio _dac;
    Controller* _controller{nullptr};
};

#endif // AUDIOMANAGER_H
