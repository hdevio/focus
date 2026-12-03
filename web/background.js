
// function FormatURLObject(url)
// {
	
// 	//let new_url = url.replace("www.", "");
// 	hostname = url.hostname.replace(/^www\./, "");
// 	pathname = url.pathname.replace(/^\/$/, '')

// 	return hostname + pathname;

	

// }
// function FormatURLString(url)
// {


// 	return url.replace(/^(https?:\/\/)?(www\.)?/, '');


// }


function CreateURLObject(url)
{

	if(url.startsWith("https://"))
	{

			return new URL(url);


	}else
	{

		

		return new URL("https://" + url);


	}




}

function action_message()
{


	port.postMessage({"action": "get_blocked_urls"});

}

// function CheckBlockList(url, detailsTabId)
// {


// 	if(blockedSites.includes(url))
// 	{

// 		//chrome.tabs.update(details.tabId, {url: "block.html" });
// 		chrome.tabs.update(detailsTabId, {url: "block.html" });

// 		return true;

// 	}else{


// 		return false;
// 	}


// }

function CheckURL(urlObject, detailsTabId)
{

	const searched_value = blockedSites.find( item =>item.hostname.replace(/^www\./, "") === urlObject.hostname.replace(/^www\./, ""));

	if(searched_value)
	{

		const regexp = new RegExp(searched_value.regexp);

		if(regexp.test(urlObject.pathname))
		{

			chrome.tabs.update(detailsTabId, {url: "block.html" });

			return true;


		}
		return false;

	}

	return false;
}

chrome.alarms.create("focus-alarm", {periodInMinutes: 0.116667});
var blockedSites = [];

const port = chrome.runtime.connectNative("focus");

port.onMessage.addListener((message) => {

	sites = [];
	for(item of message)
	{
		
		formatted_obj = CreateURLObject(item);
		
		let site = {'hostname': formatted_obj.hostname, 'pathname': formatted_obj.pathname, 'regexp': "" };
		
		if(site.pathname == "/")
		{

			site.regexp = '^/.*';

		}else{


			site.regexp = `^${site.pathname}(?:/|$)`;


		}
		

		sites.push(site);
		

	}
	blockedSites = sites;
	

});

port.onDisconnect.addListener(() =>{
	console.error("native host disconnected:", chrome.runtime.lastError);


});
chrome.alarms.onAlarm.addListener(action_message);
action_message();





function BlockUrl(details){
	
	const hostname = new URL(details.url);
	

	CheckURL(hostname, details.tabId);




}


chrome.webNavigation.onBeforeNavigate.addListener(BlockUrl)












