#include <iostream>
#include "LogManager.h"

int main() {

    std::cout << "Hello World!" << std::endl;

    LogManager::getInstance().init("log.txt");

    LOGINFO << "creat by wanan0949";
    LOGWARNING << "WARNING!";
    LOGERROR << "ERROR!";
    LOGDEBUG << "DEBUG!";

    return 0;
}