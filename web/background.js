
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


function CreateURLObject(url)
{

	if(url.startsWith("https://"))
	{

		console.log("starts with https");


	}else
	{

		console.log("does not start with https");


	}




}

function action_message()
{


	port.postMessage({"action": "get_blocked_urls"});

}

function CheckBlockList(url, detailsTabId)
{


	if(blockedSites.includes(url))
	{

		//chrome.tabs.update(details.tabId, {url: "block.html" });
		chrome.tabs.update(detailsTabId, {url: "block.html" });

		return true;

	}else{


		return false;
	}


}

function CheckURL(urlObject, detailsTabId)
{

	console.log(urlObject);

	if(urlObject.pathname == "/")
	{

		
		formatted_url = FormatURLObject(urlObject);
		

		CheckBlockList(formatted_url, detailsTabId);


	}
	else{

			formatted_hostname = FormatURLString(urlObject.hostname);

			if(!CheckBlockList(formatted_hostname, detailsTabId))
			{

				formatted_url = FormatURLObject(urlObject);
				
				//^/sport(?:/|$)

			}		

	}


}

chrome.alarms.create("focus-alarm", {periodInMinutes: 0.166667});
var blockedSites = [];

const port = chrome.runtime.connectNative("focus");

port.onMessage.addListener((message) => {

	
	blockedSites = message.map(item => FormatURLString(item));

	

});

port.onDisconnect.addListener(() =>{
	console.error("native host disconnected:", chrome.runtime.lastError);


});
chrome.alarms.onAlarm.addListener(action_message);
action_message();

//port.postMessage({"action": "get_blocked_urls"});



function BlockUrl(details){
	
	const hostname = new URL(details.url);
	

	CheckURL(hostname, details.tabId);




}


chrome.webNavigation.onBeforeNavigate.addListener(BlockUrl)












