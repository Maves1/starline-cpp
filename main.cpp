#include "starline_api.h"

int main(int argc, char **argv)
{
    const std::string login{argv[1]};
    const std::string password{argv[2]};
    const std::string appId{argv[3]};
    const std::string appSecret{argv[4]};

    const std::string slnetToken = starlineapi::auth(appId, appSecret, login, password);

    // std::cout << "slnetToken: " << slnetToken << "\n";

    return 0;
}