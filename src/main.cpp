#include "Core\Application.h"
#include "Utils\Logger.h"

int main(int argc, char* argv[])
{
    Logger::Info("Main Sarted");
    Application app;
    app.Run();
    return 0;
}