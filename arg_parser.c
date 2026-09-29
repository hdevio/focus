#include <stdio.h>
#include <curl/curl.h>




// 

//
int validate_url(char *url)
{


	CURL *curl = curl_easy_init();
	CURLcode result;
	if(curl)
	{
		
		curl_easy_setopt(curl, CURLOPT_URL, url);
		curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
		result = curl_easy_perform(curl);

		curl_easy_cleanup(curl);


	}

	if(result == CURLE_OK)
	{

		printf("Valid\n" );

	}else
	{

		printf("Not Valid\n");

	}



}



int handle_group(int argc, char **argv)
{
	printf("SUBCOMMAND: %s\n", argv[1]);
	printf("%s\n", argv[2] );



}

int handle_domain(int argc, char **argv)
{


	printf("SUBCOMMAND: %s\n", argv[1]);
	printf("%s\n", argv[2] );
	printf("%s\n", argv[3]);
}


