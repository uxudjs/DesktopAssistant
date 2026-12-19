QT += widgets sql testlib
CONFIG += console testcase c++17
TARGET = records-tests
INCLUDEPATH += ../code
SOURCES += records_test.cpp
RECORD_MODULES = databasemanager memomanager addmemodialog managememodialog importantdaymanager adddaydialog managedaydialog
for(module, RECORD_MODULES) {
    HEADERS += ../code/$${module}.h
    SOURCES += ../code/$${module}.cpp
}
