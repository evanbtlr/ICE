#include "Application.h"
#include "ResultPrinter.h"

int main() {
    try {
        Application app;
        app.run();
    }
    catch (const std::exception& e) {
        ResultPrinter::printError(e.what());
        return 1;
    }
    catch (...) {
        ResultPrinter::printError("Unknown error occurred");
        return 1;
    }

    return 0;
}

