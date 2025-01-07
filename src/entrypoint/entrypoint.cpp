#include <bits/stdc++.h>
using namespace std;
#include "nlohmann/json.hpp"
#include "library/io/env.cpp"
#include "library/logger/logger.cpp"
#include "library/config/config.cpp"
#include "library/initializer.cpp"
#include "solution/executor.cpp"

using json = nlohmann::json;

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "Usage: " << argv[0] << " <config_path>" << endl;
        return 1;
    }
    initialize(argv[1]);
    cout << "Starting program..." << endl;
    execute();
    cout << "Finished program successfully." << endl;
    finalize();
    return 0;
}