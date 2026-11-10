// const blockedSites = [
//   "github.com",
//   "wikipedia.org",
//   "example.com",
//   "youtube.com",
//   "apps.microsoft.com",
//   "facebook.com",
//   "instagram.com",
//   "chatgpt.com",
//   "tesco.com"
// ];

function FormatURLObject(url)
{
	
	//let new_url = url.replace("www.", "");
	hostname = url.hostname.replace(/^www\./, "");
	pathname = url.pathname.replace(/^\/$/, '')

	return hostname + pathname;

	

}
function FormatURLString(url)
{


	return url.replace(/^(https?:\/\/)?(www\.)?/, '');


}

var blockedSites = [];

const port = chrome.runtime.connectNative("focus");

port.onMessage.addListener((message) => {


	for(const item of message)
	{	
		
		cleaned_url = FormatURLString(item);
		blockedSites.push(cleaned_url);

	}



});

port.onDisconnect.addListener(() =>{
	console.error("native host disconnected:", chrome.runtime.lastError);


});

//const dict = {"action": "ping"};
// message = JSON.stringify(dict);


port.postMessage({"action": "get_blocked_urls"});



function BlockUrl(details){
	const hostname = new URL(details.url);
	
	formatted_url = FormatURLObject(hostname);
	console.log(formatted_url);

	if(blockedSites.includes(formatted_url))
	{

		chrome.tabs.update(details.tabId, {url: "block.html" });

	}else{


		return false
	}
	


}


chrome.webNavigation.onBeforeNavigate.addListener(BlockUrl)












