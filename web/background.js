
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

function action_message()
{


	port.postMessage({"action": "get_blocked_urls"});

}

chrome.alarms.create("focus-alarm", {periodInMinutes: 0.166667});
var blockedSites = [];

const port = chrome.runtime.connectNative("focus");

port.onMessage.addListener((message) => {

	blockedSites = message;
	console.log(blockedSites);
	// for(const item of message)
	// {	
		
	// 	cleaned_url = FormatURLString(item);
	// 	blockedSites.push(cleaned_url);

	// }



});

port.onDisconnect.addListener(() =>{
	console.error("native host disconnected:", chrome.runtime.lastError);


});
chrome.alarms.onAlarm.addListener(action_message);
action_message();

//port.postMessage({"action": "get_blocked_urls"});



function BlockUrl(details){
	//console.log(details.tabId);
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












