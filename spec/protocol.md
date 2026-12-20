# NICE Transfer Protocol (NICETP)
## Main header + sections
```nicetp
NICETP/1.0
OP: <operation>
NUM: <number>
ID: <id>
SRC: <source id>
NAME: <name>
LEN: <length>
CONT: <content>
```
Each line is separated by `\n\r`

### OP
- Always exists
- Contains an operation from the following table
| Operation | Tag | Description | Response |
|:----------|:---:|:-----------:|---------:|
| Identify | IDN | Broadcast to check for nearby networks | NET |
| Join | JON | Joins a network | ASS |
| Ping | PIG | Check to see if all members still are connected | ACK |
| Request | REQ | Requests a file inside the network | RES |
| External Request | XRQ | External request for a file | RES |
| Network response | NET | Just a response with an identifier for the network | - |
