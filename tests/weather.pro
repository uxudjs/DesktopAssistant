QT += gui network testlib
CONFIG += console testcase c++17
TARGET = weather-tests
INCLUDEPATH += ../code
HEADERS += ../code/weatherupdate.h
SOURCES += weather_test.cpp ../code/weatherupdate.cpp
RESOURCES += ../code/img.qrc
