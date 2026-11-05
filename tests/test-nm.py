import json, struct,sys 

message={"action": "get_blocked_urls"}
#message = "action: get_blocked_urls"

m=json.dumps(message).encode() 

sys.stdout.buffer.write(struct.pack("@I", len(m))+m)
