import QtQuick 6.7
import QtQuick3D 6.7
import "keyboardScript.js" as KeyboardScript

Node {
    id: keyboard

    function getKeyObjects(){
        return KeyboardScript.objects
    }

    Component.onCompleted: KeyboardScript.createKeyboard()
}
