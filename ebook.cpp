#include <iomanip>
#include <iostream>
#include <vector>


void ReadRequests(std::istream& in) {
    static const int MAX_USERS = 100000;
    static const int MAX_PAGES = 1000;
    std::vector<int> users_results(MAX_USERS + 1, 0);
    std::vector<int> users_on_nth_page(MAX_PAGES + 1, 0);

    int requests_count;
    in >> requests_count >> std::ws;
    int total_users = 0;
    for(int i = 0; i < requests_count; ++i) {
        std::string request_type;
        std::string user;
        int user_number;

        in >> request_type;
        if(request_type == "READ") {
            in >> user;
            std::string page;
            in >> page;
            user_number = std::stoi(user);
            int page_number = std::stoi(page);
            if(users_results[user_number] == 0) {
                ++total_users;
            }

            for(int j = std::min(users_results[user_number] + 1, MAX_PAGES); j <= page_number; ++j) {
                ++users_on_nth_page[j];
            }

            users_results[user_number] = page_number;
        } else if(request_type == "CHEER") {
            in >> user;
            user_number = std::stoi(user);
            if(users_results[user_number] == 0) {
                std::cout << 0 << std::endl;
            } else if(users_on_nth_page[users_results[user_number]] == 1) {
                std::cout << 1 << std::endl;
            } else {
                int weak_readers = total_users - (users_on_nth_page[users_results[user_number]]);
                double result = static_cast<double>(weak_readers) / static_cast<double>(total_users - 1);
                std::cout << std::setprecision(6) << result << std::endl;
            }
        }
    }
}

int main()
{
    ReadRequests(std::cin);
    return 0;
}
