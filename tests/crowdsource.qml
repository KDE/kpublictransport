/*
    SPDX-FileCopyrightText: 2026 Volker Krause <vkrause@kde.org>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

pragma ComponentBehavior: Bound

import QtCore
import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as QQC2
import QtQuick.Dialogs as Dialogs
import org.kde.kirigami as Kirigami
import org.kde.kpublictransport as PublicTransport
import org.kde.kpublictransport.ui as PublicTransport
import org.kde.kpublictransport.contribute as PublicTransport

Kirigami.ApplicationWindow {
    id: root
    title: "Crowd-sourced realtime position data"

    width: 540
    height: 720

    PublicTransport.Manager {
        id: ptMgr
    }

    PublicTransport.Contributor {
        id: contributor
        manager: ptMgr
    }

    property PublicTransport.location stop

    Component {
        id: stopPicker
        PublicTransport.StopPickerPage {
            title: "Pick stop"
            publicTransportManager: ptMgr
            onLocationChanged: root.stop = location
        }
    }

    pageStack.initialPage: Kirigami.Page {
        ColumnLayout {
            QQC2.Button {
                text: root.stop.name !== "" ? root.stop.name : "Select stop..."
                onClicked: Kirigami.ApplicationWindow.window.pageStack.push(stopPicker)
            }
            QQC2.ComboBox {
                model: PublicTransport.StopoverQueryModel {
                    manager: ptMgr
                    request.stop: root.stop
                    request.dateTime: new Date()
                    request.backends: ["un_transitous"]
                }
                valueRole: "stopover"
                displayText: currentValue.scheduledDepartureTime + " - " + currentValue.route.line.name + " - " + currentValue.route.direction
                onCurrentValueChanged: {
                    let jny = new PublicTransport.journeySection();
                    console.log(currentValue.tripIdentifier("transitous"));
                    jny.setIdentifier("transitous", currentValue.tripIdentifier("transitous"));
                    contributor.trip = jny;
                }
            }
            QQC2.Button {
                text: checked ? "Stop" : "Start"
                checkable: true
                onClicked: checked ? contributor.start() : contributor.reset()
            }
            QQC2.Label {
                text: {
                    switch (contributor.status) {
                        case PublicTransport.Contributor.NoTrip:
                            return "Unkown trip."
                        case PublicTransport.Contributor.NotWanted:
                            return "No data needed for this trip."
                    }
                    return "Status: " + contributor.status
                }
            }
            // TODO position entry
        }
    }
}
