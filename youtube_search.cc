#include "webui/webui.hh"
#include <iostream>

int main(int argc, char **argv){

    char usage[] = R"(youtube_search takes a single argument, Which is the queery you want to search the youtube for. And ignores excessive arguments.
    )";

    if (argc == 1){
        std::cout << usage;
        return 0;
    }
    if (argc > 2){
        std::cout << "Ignoring the other arguments. This is completely harmless but if this was meant to be a full queery then this might not give the intended results.\n";
    }

    std::string arg = argv[1];

    if (arg == "-d"){
        std::cout << usage;
        return 0;
    }

    try {

        webui::Window window("Youtube Search - " + arg, 500, 500, "/tmp/betterwebutils-cookies.db", 5000, false);

        // window.hide();

        window.load_url(
            "https://www.youtube.com/results?search_query=" + arg
        );

        window.page_loaded([&window](){
            std::string content = window.execute_js_and_get_complex(R"(
var result = "";

for (var n = 0;n < document.getElementsByTagName("ytd-video-renderer").length;n++){
	var title = document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByTagName("yt-formatted-string").item(0).innerText;
	var thumbnail = document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByTagName("img").item(0).src;
	var views = document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByTagName("ytd-video-meta-block").item(0).innerText;
	var creator = document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByTagName("ytd-channel-name").item(0).getElementsByTagName("a").item(0).innerText;
	var visible_description = (document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByClassName("metadata-snippet-container-one-line").item(0) !== null)? document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByClassName("metadata-snippet-container-one-line").item(0).innerText : "No Description Provided."

    result += `Rank: ${n}
Video title: ${title}
Thumbnail url: ${thumbnail}
Views & Time: ${views}
Creator: ${creator}
Visible Description: ${visible_description}
---
`;
}


return result;  
            )"); // Load from scripts/youtube/search_result_extraction.js
            std::cout << "Search content: " << content <<'\n';
            window.quit();
        }, 1000);

        window.run();

    }
    catch(webui::BridgeError& err){
        std::cout << "Error: ";
        std::cout << err.what() << '\n';
        return 1;
    }
    catch (...){
        std::cout << "An unknown error occured! Could not perform the search.\n";
        return 1;
    }

}