#!/usr/bin/env -S python3 -u


import sys
import json
import struct



def getURLs():  

    blocked_urls ={}

    urls_array = ['https://www.facebook.com', 'https://www.google.com']


    blocked_urls['urls'] = urls_array

    return blocked_urls




# Read a message from stdin and decode it.
def getMessage():
    rawLength = sys.stdin.buffer.read(4)
    if len(rawLength) == 0:
        sys.exit(0)
    messageLength = struct.unpack('@I', rawLength)[0]
    message = sys.stdin.buffer.read(messageLength).decode('utf-8')

    
    return json.loads(message)


def parseMessage(receivedMessage):

    if not isinstance(receivedMessage, dict):
        print("not dictionary")
        exit(-1)

    for key, value in receivedMessage.items():
         if value == "get_blocked_urls":
            urls = getURLs()
            #sendMessage(encodeMessage(f"{urls}"))

            sendMessage(encodeMessage('{"urls": ["https://www.facebook.com", "https://www.google.com"] }'))
    



# Encode a message for transmission,
# given its content.
def encodeMessage(messageContent):
    # https://docs.python.org/3/library/json.html#basic-usage
    # To get the most compact JSON representation, you should specify
    # (',', ':') to eliminate whitespace.
    # We want the most compact representation because the browser rejects # messages that exceed 1 MB.
    encodedContent = json.dumps(messageContent, separators=(',', ':')).encode('utf-8')
    encodedLength = struct.pack('@I', len(encodedContent))
    return {'length': encodedLength, 'content': encodedContent}

# Send an encoded message to stdout
def sendMessage(encodedMessage):
    sys.stdout.buffer.write(encodedMessage['length'])
    sys.stdout.buffer.write(encodedMessage['content'])
    sys.stdout.buffer.flush()

while True:

    receivedMessage = getMessage()
        
    parseMessage(receivedMessage) 

    # for key, value in receivedMessage.items():
    #      if value == "get_blocked_urls":
             
    #          sendMessage(encodeMessage('{"urls": ["https://www.facebook.com", "https://www.google.com"] }'))



    if receivedMessage == "ping":
        
        sendMessage(encodeMessage('{"urls": "https://www.facebook.com"}'))
