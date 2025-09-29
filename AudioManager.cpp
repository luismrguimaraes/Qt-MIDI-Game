#include "AudioManager.h"
#include "Controller.h"

int audioCallback( void *outputBuffer, void *inputBuffer, unsigned int nBufferFrames, double streamTime, RtAudioStreamStatus status,  void * userDataArg )
{
    //qDebug() << Q_FUNC_INFO;
    Controller *controller = static_cast<Controller*>(userDataArg);


}

AudioManager::AudioManager(QObject *parent)
    : QObject{parent}
{
    _controller = static_cast<Controller*>(parent);

    qDebug() << Q_FUNC_INFO << "CNONTROLLER POINTER" << parent;

    std::vector<unsigned int> deviceIds = _dac.getDeviceIds();

    if ( deviceIds.size() < 1 ) {
        std::cout << "\nNo audio devices found!\n";
        exit( 0 );
    }

    RtAudio::StreamParameters parameters;

    parameters.deviceId = _dac.getDefaultOutputDevice();
    parameters.nChannels = 2;
    parameters.firstChannel = 0;

    unsigned int sampleRate = 44100;
    unsigned int bufferFrames = 512; // 256 sample frames

    if (_dac.openStream( &parameters, NULL, RTAUDIO_FLOAT64, sampleRate, &bufferFrames, &audioCallback, (void *)_controller) )
    {
        qDebug() << Q_FUNC_INFO << "Error opening stream" << _dac.getErrorText();
    }

    if (_dac.startStream())
    {
        qDebug() << Q_FUNC_INFO << "Error starting stream" << _dac.getErrorText();
    }
}

AudioManager::~AudioManager()
{
    if (_dac.isStreamRunning())
        _dac.stopStream();

    if (_dac.isStreamOpen())
        _dac.closeStream();
}

