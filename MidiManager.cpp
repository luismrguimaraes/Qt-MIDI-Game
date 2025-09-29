#include "MidiManager.h"

void midiCallback( double deltatime, std::vector< unsigned char > *message, void *userData )
{
    qDebug() << Q_FUNC_INFO << "midi received";

    unsigned int nBytes = message->size();
    for ( unsigned int i=0; i<nBytes; i++ )
        std::cout << "Byte " << i << " = " << (int)message->at(i) << ", ";
    if ( nBytes > 0 )
        std::cout << "stamp = " << deltatime << std::endl;
}

MidiManager::MidiManager(QObject *parent) :
    QObject{parent}
{
    unsigned int nPorts = _midiIn.getPortCount();

    if (nPorts==0)
    {
        qDebug() << Q_FUNC_INFO << "no ports available";
    }
    else
    {
        _midiIn.openPort(0);
        _midiIn.ignoreTypes( false, false, false );
        _midiIn.setCallback(midiCallback, this);
    }
}

MidiManager::~MidiManager()
{
}
