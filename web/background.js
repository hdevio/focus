const blockedSites = [
  "github.com",
  "wikipedia.org",
  "example.com",
  "youtube.com",
  "x.com",
  "apps.microsoft.com",
  "facebook.com",
  "instagram.com",
  "chatgpt.com",
  "tesco.com"
];
 

function FormatURL(url)
{

	let new_url = url.replace("www.", "");


	return new_url;

}

function BlockUrl(details){
	const hostname = new URL(details.url).hostname;
	formatted_url = FormatURL(hostname);
	console.log(formatted_url);

	if(blockedSites.includes(formatted_url))
	{

		chrome.tabs.update(details.tabId, {url: "block.html" });

	}else{


		return false
	}
	


}


chrome.webNavigation.onBeforeNavigate.addListener(BlockUrl)


const port = chrome.runtime.connectNative("focus");

port.onMessage.addListener((message) => {

	console.log(message);

	// const blocked_urls = JSON.parse(message);
	
	
	// for (const [key, value] of Object.entries(blocked_urls)) {
    // 	if(key == 'urls')
    // 	{
    // 		for(var i = 0; i < value.length; i++){

    // 			console.log(value[i]);

    // 		}
    // 	}
	// }



});

port.onDisconnect.addListener(() =>{
	console.error("native host disconnected:", chrome.runtime.lastError);


});

//const dict = {"action": "ping"};
// message = JSON.stringify(dict);


port.postMessage({"action": "get_blocked_urls"});










