#!/usr/bin/env -S python3 -u


import sys
import json
import struct
import sqlite3
from pathlib import Path

home = Path.home()
database_path = Path(f"{home}/focus/focus.db")


# urls_list = []

# with sqlite3.connect(database_path) as conn:

#     cursor = conn.cursor()
#     # result = cursor.execute("select session_id, group_name, json_group_array(u.url) as urls from sessions as s left join groups as g on s.group_Id = g.group_Id left join group_urls as u on u.group_Id = g.group_Id where s.Active = 1 group by session_id, g.group_name")
#     result = cursor.execute("select session_id, group_name, string_agg(u.url, ',') as urls from sessions as s left join groups as g on s.group_Id = g.group_Id left join group_urls as u on u.group_Id = g.group_Id where s.Active = 1 group by session_id, g.group_name")

# for row in result.fetchall():
#     session_id, group_name, urls = row
    
#     blocks = urls.split(',')
    
#     for item in blocks:
#         urls_list.append(item)

# print(urls_list)



def getURLs():  

    urls_list = []

    with sqlite3.connect(database_path) as conn:

        cursor = conn.cursor()
        #result = cursor.execute("select session_id, group_name, json_group_array(u.url) as urls from sessions as s left join groups as g on s.group_Id = g.group_Id left join group_urls as u on u.group_Id = g.group_Id where s.Active = 1 group by session_id, g.group_name")
        result = cursor.execute("select session_id, group_name, string_agg(u.url, ',') as urls from sessions as s left join groups as g on s.group_Id = g.group_Id left join group_urls as u on u.group_Id = g.group_Id where s.Active = 1 group by session_id, g.group_name")
    for row in result.fetchall():
        session_id, group_name, urls = row
        #blocks ={"session_id": session_id, "urls": urls}

        blocks = urls.split(',')
    
        for item in blocks:
            urls_list.append(item)


    return urls_list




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
            sendMessage(encodeMessage(urls))
            #sendMessage(encodeMessage(f'{"urls": {urls} }'))
            #print(urls) 
            #sendMessage(encodeMessage('{"urls": ["https://www.facebook.com", "https://www.google.com"]}'))
    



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

