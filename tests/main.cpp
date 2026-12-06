#include <cstdlib>

#include <starline-cpp/starline_api.h>

std::string getEnv(const std::string &name)
{
    const char *value = std::getenv(name.c_str());

    if (!value)
        throw std::runtime_error("Missing environment variable: " + name);

    return value;
}

int main(int argc, char **argv)
{
    const std::string login = getEnv("SL_LOGIN");
    const std::string password = getEnv("SL_PASSWORD");
    const std::string appId = getEnv("SL_APP_ID");
    const std::string appSecret = getEnv("SL_APP_SECRET");

    const std::string slnetToken = starlineapi::auth(appId, appSecret, login, password);

    std::cout << "slnetToken: " << slnetToken << "\n";

    return 0;
}