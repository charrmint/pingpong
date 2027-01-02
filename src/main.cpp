#include <iostream>
#include <curl/curl.h>
#include <cstdlib>
#include <fstream>
#include <string>

using std::cout;
using std::cerr;
using std::string;

int main() {
    cout << "pingpong" << '\n';
    cout << curl_version() << '\n';

    const string prefix = "REPPILOT_HEARTBEAT_TOKEN"; 
    const char* value = std::getenv(prefix.c_str());
    string token = value ? value : "";

    if (token.empty()) {
        std::fstream env_file(".env");
        const string env_prefix = prefix + "=";

        for (string line; std::getline(env_file, line);) {    
            if (line.starts_with(env_prefix)) {
                // extract token
                token = line.substr(env_prefix.size());
                break;
            }
        }
    }

    if (token.empty()) {
        std::cerr << "Set REPPILOT_HEARTBEAT_TOKEN in .env\n";
        return 1;
    }

    string rep_pilot_url = "https://rep-pilot.vercel.app/api/heartbeat";
    
    CURL* request = curl_easy_init();
    curl_slist* headers = nullptr;
    
    // set request URL/endpoint
    CURLcode result = curl_easy_setopt(
        request, CURLOPT_URL, rep_pilot_url.c_str()
    );
    // set request timeout
    if (result == CURLE_OK) {
        result = curl_easy_setopt(request, CURLOPT_TIMEOUT, 10L);
    }
    // set request headers which contain auth token
    if (result == CURLE_OK) {
        string authorization = string("Authorization: Bearer ") + token;
        headers = curl_slist_append(nullptr, authorization.c_str());
        result = curl_easy_setopt(request, CURLOPT_HTTPHEADER, headers);
    }
    // perform request
    if (result == CURLE_OK) {
        result = curl_easy_perform(request);
    }

    long http_status = 0;
    // get http status and save to address
    if (result == CURLE_OK) {
        result = curl_easy_getinfo(request, CURLINFO_RESPONSE_CODE, &http_status);
    }

    if (result != CURLE_OK) {
        cerr << curl_easy_strerror(result) << "\n";
    } else {
        switch(http_status) {
            case 200:
                cout << "HTTP 200: Succeeded" << "\n";
                break;
            case 401:
                cerr << "HTTP 401: Unauthorized" << "\n";
                break;
            case 503:
                cerr << "HTTP 503: Unavailable" << "\n";
                break;
            default:
                cerr << "Unexpected status code: " << http_status << "\n";
                break;
        }
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(request);
    curl_global_cleanup();
    
    return (result == CURLE_OK && http_status == 200 )? 0 : 1;
}