#include <iostream>
#include <curl/curl.h>

using std::cout;
using std::string;

int main() {
    cout << "pingpong" << '\n';
    cout << curl_version() << '\n';

    string rep_pilot_url = "https://rep-pilot.vercel.app/";

    CURL* request = curl_easy_init();

    CURLcode result = curl_easy_setopt(
        request, CURLOPT_URL, rep_pilot_url.c_str()
    );
    if (result == CURLE_OK) {
        result = curl_easy_setopt(request, CURLOPT_TIMEOUT, 10L);
    }
    if (result == CURLE_OK) {
        result = curl_easy_perform(request);
    }

    long http_status = 0;
    if (result == CURLE_OK) {
        result = curl_easy_getinfo(request, CURLINFO_RESPONSE_CODE, &http_status);
    }

    if (result == CURLE_OK) {
        cout << "\nHTTP" << http_status << "\n";
    } else {
        cout << curl_easy_strerror(result) << "\n";
    }

    curl_easy_cleanup(request);
    curl_global_cleanup();
    
    return result == CURLE_OK ? 0 : 1;
}