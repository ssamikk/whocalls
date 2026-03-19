import QtQuick 2.15
import QtQuick.Controls 2.15
import whocalls 1.0
import Qt.labs.platform 1.1

ApplicationWindow {
    width: 800
    minimumWidth: 600
    height: 600
    minimumHeight: 400
    visible: true
    title: qsTr("Кто звонил")
    property bool loading: true;

    FileDialog {
        id: saveDialog
        title: "Сохранить звонки как..."
        fileMode: FileDialog.SaveFile
        nameFilters: ["CSV файлы (*.csv)"]

        onAccepted: {
            let path = file.toString()
            path = path.replace(/^(file:\/{3})|(file:\/{2})/, "")

            loading = true
            if (fileMode === FileDialog.SaveFile) {
                console.log("Сохраняем в:", path)
                callModel.saveAsync(path)
            } else {
                console.log("Загружаем из:", path)
                callModel.loadAsync(path)
            }
        }
    }

    Button {
        id: saveButton
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.rightMargin: 20
        anchors.topMargin: 20
        text: "Сохранить выбранные"
        width: 40
        onClicked: {
            saveDialog.title = "Сохранить звонки как..."
            saveDialog.fileMode = FileDialog.SaveFile
            saveDialog.open()
        }
        icon.source: "qrc:/save.png"
        display: AbstractButton.IconOnly
    }

    Button {
        id: loadButton
        anchors.top: parent.top
        anchors.right: saveButton.left
        anchors.rightMargin: 20
        anchors.topMargin: 20
        text: "Загрузить CSV"
        width: 40
        onClicked: {
            saveDialog.title = "Загрузить журнал звонков ..."
            saveDialog.fileMode = FileDialog.OpenFile
            saveDialog.open()
        }
        icon.source: "qrc:/open.png"
        display: AbstractButton.IconOnly
    }

    TextField {
        id: textField
        anchors.top: parent.top
        anchors.left: parent.left
        anchors.leftMargin: 20
        anchors.right: loadButton.left
        anchors.rightMargin: 20
        anchors.topMargin: 20
        placeholderText: qsTr("Текст для фильтра")
        onTextChanged: proxyModel.setFilterFixedString(text)
    }

    CallModel {
        id: callModel
        onLoadingFinished: loading = false
        onSaveFinished: loading = false
        Component.onCompleted: loadAsync("data.csv")
    }

    // 2. Создаем прокси и привязываем её к основной по ID
    MySortFilterProxyModel {
        id: proxyModel
        sourceModel: callModel // Передаем ID созданного выше объекта
        dynamicSortFilter: true
        filterKeyColumn: -1
        filterCaseSensitivity: Qt.CaseInsensitive
        sortRole: Qt.DisplayRole
    }

    HorizontalHeaderView {
        id: headerView
        syncView: tableView
        anchors.top: textField.bottom
        anchors.left: parent.left
        anchors.leftMargin: 10
        anchors.right: parent.right
        anchors.rightMargin: 10
        anchors.topMargin: 10

        property int currentSortOrder: Qt.AscendingOrder
        property int lastSortColumn: -1

        delegate: Rectangle {
            implicitHeight: 40
            implicitWidth: 100
            border.width: 1
            color: "#eeeeee"

            Text {
                text: model.display
                anchors.centerIn: parent
                font.bold: true
            }

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    if (headerView.lastSortColumn === index) {
                        headerView.currentSortOrder = (headerView.currentSortOrder === Qt.AscendingOrder)
                                ? Qt.DescendingOrder : Qt.AscendingOrder;
                    } else {
                        headerView.currentSortOrder = Qt.AscendingOrder;
                        headerView.lastSortColumn = index;
                    }

                    proxyModel.sortByColumn(index, headerView.currentSortOrder);

                    console.log("Сортировка колонки:", index, "Порядок:", headerView.currentSortOrder);
                }
            }
        }
    }

    TableView {
        id: tableView
        anchors.top: headerView.bottom
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 5
        anchors.left: headerView.left
        anchors.right: headerView.right
        columnSpacing: 1
        rowSpacing: 1
        clip: true

        model: proxyModel

        delegate: Rectangle {
            implicitWidth: 100
            implicitHeight: 50
            border.width: 1
            border.color: "#cccccc"
            color: "white"

            TextField {
                visible: column === 0
                anchors.fill: parent
                text: model.display
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                validator: IntValidator { bottom: 0; top: 2147483647 }
                inputMethodHints: Qt.ImhDigitsOnly

                onEditingFinished: {
                    if (acceptableInput) {
                        model.display = text
                    } else {
                        text = model.display
                    }
                }
            }

            TextField {
                visible: column === 1
                anchors.fill: parent
                inputMask: "9999.99.99 99:99"
                text: model.display

                selectByMouse: true
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter

                onEditingFinished: {
                    model.display = text
                    focus = false
                }
            }

            TextField {
                visible: column > 1 && column < 4
                anchors.fill: parent
                text: display
                selectByMouse: true
                background: null
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter

                onEditingFinished: {
                    model.display = text
                }
            }

            CheckBox {
                   anchors.fill: parent
                   visible: column === 4
                   checked: model.display
                   onToggled: {
                       model.display = checked
                   }
                   text: checked ? "Да" : "Нет"
               }

            CheckBox {
                visible: column === 5
                anchors.centerIn: parent
                checked: model.selected
                onToggled: model.selected = checked
            }
        }
        columnWidthProvider: function (column) {
            return tableView.width / 6;
        }
    }

    Rectangle {
        id: loadingPage
        anchors.fill: parent
        visible: loading
        color: Qt.rgba(0, 0, 0, 0.5)

        BusyIndicator {
            id: loadingIndicator
            anchors.centerIn: parent
            running: loading
        }

        MouseArea {
            anchors.fill: parent
            onClicked: {}
        }

        Text {
            text: "Ждем загрузку/выгрузку ..."
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: loadingIndicator.bottom
            anchors.topMargin: 10
            horizontalAlignment: Text.AlignHCenter
        }
    }
}
