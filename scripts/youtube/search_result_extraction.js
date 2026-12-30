// Simply logs the video meta data in console

var result = [];

for (var n = 0;n < document.getElementsByTagName("ytd-video-renderer").length;n++){
	// var n = 5;
	var title = document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByTagName("yt-formatted-string").item(0).innerText;
	var thumbnail = document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByTagName("img").item(0).src;
	var views = document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByTagName("ytd-video-meta-block").item(0).innerText;
	var creator = document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByTagName("ytd-channel-name").item(0).getElementsByTagName("a").item(0).innerText;
	var visible_description = (document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByClassName("metadata-snippet-container-one-line").item(0) !== null)? document.getElementsByTagName("ytd-video-renderer").item(n).getElementsByClassName("metadata-snippet-container-one-line").item(0).innerText : "No Description Provided."

	// console.log(
	// 	"Rank: ", n, '\n',
	//     "Video title: ", title, '\n',
	//     "Thumbnail url: ", thumbnail, '\n', 
	//     "Views & Time: ", views, '\n',
	//     "Creator: ", creator, '\n',
	//     "Visible description: ", visible_description
	// ); 	
	
	// console.log("---")

    result.push(`Rank: ${n}
Video title: ${title}
Thumbnail url: ${thumbnail}
Views & Time: ${views}
Creator: ${creator}
Visible Description: ${visible_description}
---
`);
}


return result;