# CCNerdScreenSaver - Term list

957 built-in terms in 21 topics. Generated from `data/terms.txt` by `tools/make_terms_md.py`.

## Topics

- [HTTP status codes](#http-status-codes) (61) - id `http`
- [Networking](#networking) (92) - id `net`
- [E-mail](#e-mail) (35) - id `mail`
- [Web & APIs](#web--apis) (57) - id `web`
- [Security](#security) (61) - id `sec`
- [Hardware](#hardware) (47) - id `hw`
- [Operating systems & Windows](#operating-systems--windows) (60) - id `os`
- [Programming](#programming) (66) - id `dev`
- [Cloud & virtualization](#cloud--virtualization) (35) - id `cloud`
- [Data & storage](#data--storage) (37) - id `data`
- [Errors & legends](#errors--legends) (40) - id `err`
- [Units & numbers](#units--numbers) (27) - id `units`
- [Well-known ports](#well-known-ports) (34) - id `ports`
- [Shell & commands](#shell--commands) (39) - id `shell`
- [Nerd culture & slang](#nerd-culture--slang) (44) - id `culture`
- [AI & machine learning](#ai--machine-learning) (22) - id `ai`
- [Gaming](#gaming) (45) - id `gaming`
- [Game consoles](#game-consoles) (32) - id `consoles`
- [Retro consoles](#retro-consoles) (32) - id `retroconsoles`
- [Retro computers](#retro-computers) (41) - id `retrocomputers`
- [Commodore & Amiga](#commodore--amiga) (50) - id `commodore`

## HTTP status codes

| Term | Long form | Explanation |
|---|---|---|
| **100** | Continue | The server got the request headers - the client may now send the body. |
| **101** | Switching Protocols | The server switches protocols as requested, e.g. from HTTP to WebSocket. |
| **102** | Processing | WebDAV: the request is still being processed, please don't time out. |
| **103** | Early Hints | Lets the browser preload resources while the server prepares the real response. |
| **200** | OK | Everything worked. The most boring and most wanted status code of all. |
| **201** | Created | The request succeeded and a new resource was created. |
| **202** | Accepted | The request was accepted but has not been processed yet. Maybe later. Maybe. |
| **203** | Non-Authoritative Information | The response was modified by a transforming proxy. |
| **204** | No Content | Success, but there is nothing to send back. |
| **205** | Reset Content | Success - the client should reset the form or view. |
| **206** | Partial Content | Only a range of the resource is delivered - used for resumed downloads and video seeking. |
| **207** | Multi-Status | WebDAV: the body contains status codes for several operations. |
| **226** | IM Used | The server applied instance manipulations (delta encoding) to the response. |
| **300** | Multiple Choices | There are several representations of the resource - pick one. |
| **301** | Moved Permanently | The resource has a new URL forever. Search engines update their links. |
| **302** | Found | Temporary redirect. The resource is somewhere else right now. |
| **303** | See Other | Go and GET the result at another URL - typical after a form POST. |
| **304** | Not Modified | Your cached copy is still valid. Saves bandwidth. |
| **307** | Temporary Redirect | Temporary redirect that keeps the original HTTP method. |
| **308** | Permanent Redirect | Permanent redirect that keeps the original HTTP method. |
| **400** | Bad Request | The server cannot understand the request - malformed syntax. |
| **401** | Unauthorized | Actually means unauthenticated: credentials are missing or wrong. |
| **402** | Payment Required | Reserved for future use since the 1990s. The future is still loading. |
| **403** | Forbidden | The server knows who you are and still says no. |
| **404** | Not Found | The requested resource does not exist. The most famous error on the web. |
| **405** | Method Not Allowed | The resource exists, but not for this HTTP method (e.g. POST on a read-only URL). |
| **406** | Not Acceptable | The server cannot deliver a format the client accepts. |
| **407** | Proxy Authentication Required | Like 401, but the proxy wants your credentials. |
| **408** | Request Timeout | The client took too long to send the request. |
| **409** | Conflict | The request conflicts with the current state of the resource, e.g. an edit collision. |
| **410** | Gone | The resource was here, has been deleted on purpose and will not come back. |
| **411** | Length Required | The server wants a Content-Length header. |
| **412** | Precondition Failed | A condition in the request headers (e.g. If-Match) was not met. |
| **413** | Content Too Large | The request body is bigger than the server is willing to process. |
| **414** | URI Too Long | The URL is too long. Somebody put an entire novel into a query string. |
| **415** | Unsupported Media Type | The server does not support the format of the request body. |
| **416** | Range Not Satisfiable | The requested byte range is outside the file. |
| **417** | Expectation Failed | The server cannot meet the Expect header of the request. |
| **418** | I'm a teapot | April Fools' joke from RFC 2324 (HTCPCP): a teapot refuses to brew coffee. |
| **421** | Misdirected Request | The request reached a server that cannot answer for this host. |
| **422** | Unprocessable Content | Syntax is fine, but the content makes no sense to the server. |
| **423** | Locked | WebDAV: the resource is locked. |
| **425** | Too Early | The server does not want to risk processing a request that might be replayed. |
| **426** | Upgrade Required | The client must switch to another protocol, e.g. TLS. |
| **428** | Precondition Required | The server requires conditional requests to avoid lost updates. |
| **429** | Too Many Requests | Rate limited. Slow down, cowboy. |
| **431** | Request Header Fields Too Large | The headers are too big - often a cookie that grew out of control. |
| **444** | No Response | nginx: the server closed the connection without sending anything. |
| **451** | Unavailable For Legal Reasons | Blocked for legal reasons. The number is a nod to "Fahrenheit 451". |
| **499** | Client Closed Request | nginx: the client gave up before the server answered. |
| **500** | Internal Server Error | Something broke on the server. Check the logs. It's always in the logs. |
| **501** | Not Implemented | The server does not support the requested functionality. |
| **502** | Bad Gateway | A proxy or gateway got an invalid answer from the server behind it. |
| **503** | Service Unavailable | The server is overloaded or down for maintenance. |
| **504** | Gateway Timeout | A proxy or gateway waited too long for the server behind it. |
| **505** | HTTP Version Not Supported | The server does not speak this HTTP version. |
| **507** | Insufficient Storage | WebDAV: the server is out of disk space. |
| **508** | Loop Detected | WebDAV: the server found an infinite loop. Infinite loops are infinite. |
| **511** | Network Authentication Required | Captive portal - log in to the hotel Wi-Fi first. |
| **521** | Web Server Is Down | Cloudflare: the origin server refused the connection. |
| **522** | Connection Timed Out | Cloudflare: the origin server did not answer in time. |

## Networking

| Term | Long form | Explanation |
|---|---|---|
| **TCP** | Transmission Control Protocol | Reliable, connection-oriented transport: ordered delivery, retransmits, flow control. |
| **UDP** | User Datagram Protocol | Fire and forget: fast, connectionless, no delivery guarantee. Used by DNS, VoIP, games. |
| **IP** | Internet Protocol | Addresses and routes packets between networks. The postman of the internet. |
| **IPv4** | Internet Protocol version 4 | 32-bit addresses like 192.168.1.1 - about 4.3 billion, all gone. |
| **IPv6** | Internet Protocol version 6 | 128-bit addresses like 2001:db8::1 - enough for every grain of sand. |
| **ICMP** | Internet Control Message Protocol | Error and diagnostic messages for IP - ping and traceroute use it. |
| **ARP** | Address Resolution Protocol | Finds the MAC address that belongs to an IPv4 address in the local network. |
| **NDP** | Neighbor Discovery Protocol | The IPv6 replacement for ARP, plus router discovery. |
| **DNS** | Domain Name System | The phone book of the internet: translates names like example.com into IP addresses. |
| **DHCP** | Dynamic Host Configuration Protocol | Hands out IP addresses, gateway and DNS servers to clients automatically. |
| **NAT** | Network Address Translation | Lets many private devices share one public IP address. |
| **CGNAT** | Carrier-Grade NAT | NAT done by your ISP - you don't even get your own public IPv4 address. |
| **MAC** | Media Access Control address | 48-bit hardware address of a network interface, e.g. 00:1A:2B:3C:4D:5E. |
| **LAN** | Local Area Network | The network in your office or home. |
| **WAN** | Wide Area Network | Network across large distances - from your router's view: the internet. |
| **WLAN** | Wireless Local Area Network | A LAN without cables, based on IEEE 802.11. |
| **VLAN** | Virtual LAN | Splits one physical switch into several logically separated networks (IEEE 802.1Q). |
| **VPN** | Virtual Private Network | Encrypted tunnel over an untrusted network into a trusted one. |
| **SSID** | Service Set Identifier | The name of a wireless network. |
| **WPA3** | Wi-Fi Protected Access 3 | Current security standard for wireless networks, uses SAE instead of a pre-shared key handshake. |
| **PoE** | Power over Ethernet | Power and data over the same network cable - for access points, cameras, phones. |
| **SFP** | Small Form-factor Pluggable | Hot-pluggable transceiver module for fiber or copper uplinks. |
| **MTU** | Maximum Transmission Unit | Largest packet a link can carry - 1500 bytes on classic Ethernet. |
| **TTL** | Time To Live | Hop counter in IP packets (or cache lifetime in DNS). Stops packets from circling forever. |
| **RTT** | Round-Trip Time | Time for a packet to go there and come back. |
| **Latency** |  | The delay before data starts arriving. Measured in milliseconds, felt in rage. |
| **Jitter** |  | Variation in latency. Bad for voice and video calls. |
| **Packet loss** |  | Packets that never arrive. Leads to retransmits, stutter and choppy calls. |
| **Bandwidth** |  | Maximum data rate of a connection - how wide the pipe is, not how fast the water flows. |
| **QoS** | Quality of Service | Prioritizes certain traffic, e.g. VoIP over downloads. |
| **BGP** | Border Gateway Protocol | Routing protocol between the big networks of the internet. Held together by trust and duct tape. |
| **OSPF** | Open Shortest Path First | Link-state routing protocol inside an organization's network. |
| **STP** | Spanning Tree Protocol | Prevents loops in switched networks by blocking redundant paths. |
| **LACP** | Link Aggregation Control Protocol | Bundles several physical links into one logical link. |
| **CIDR** | Classless Inter-Domain Routing | Notation like 10.0.0.0/8 - the number of network bits after the slash. |
| **Subnet mask** |  | Separates network and host part of an IPv4 address, e.g. 255.255.255.0 = /24. |
| **Gateway** |  | The router that forwards traffic out of the local network. |
| **Router** |  | Connects networks and forwards packets between them (layer 3). |
| **Switch** |  | Connects devices in a LAN and forwards frames by MAC address (layer 2). |
| **Hub** |  | Dumb predecessor of the switch: repeats every frame on every port. Collisions included. |
| **Firewall** |  | Filters network traffic according to rules. The bouncer of the network. |
| **DMZ** | Demilitarized Zone | Separate network segment for servers reachable from the internet. |
| **Proxy** |  | A server that makes requests on behalf of clients. |
| **Reverse proxy** |  | Sits in front of servers and accepts requests for them - TLS offloading, caching, load balancing. |
| **Load balancer** |  | Distributes requests across several servers. |
| **NTP** | Network Time Protocol | Synchronizes clocks over the network. Kerberos gets angry without it. |
| **SNMP** | Simple Network Management Protocol | Monitors and manages network devices. "Simple" is relative. |
| **LLDP** | Link Layer Discovery Protocol | Devices announce who they are to their direct neighbors. |
| **SMB** | Server Message Block | Windows file and printer sharing protocol. |
| **NFS** | Network File System | File sharing protocol from the Unix world. |
| **FTP** | File Transfer Protocol | File transfer from 1971. Passwords in plain text included. |
| **SFTP** | SSH File Transfer Protocol | File transfer over SSH. Not FTP with an S - a completely different protocol. |
| **FTPS** | FTP Secure | Classic FTP wrapped in TLS. |
| **TFTP** | Trivial File Transfer Protocol | Tiny file transfer over UDP, used for PXE boot and firmware updates. |
| **SSH** | Secure Shell | Encrypted remote login and command execution. |
| **Telnet** |  | Unencrypted remote terminal protocol. Please don't. Except to test a port. |
| **RDP** | Remote Desktop Protocol | Microsoft's protocol for remote desktop sessions. |
| **VNC** | Virtual Network Computing | Platform-independent remote screen sharing. |
| **LDAP** | Lightweight Directory Access Protocol | Queries and modifies directory services like Active Directory. |
| **Kerberos** |  | Ticket-based authentication protocol, named after the three-headed dog of Greek myth. |
| **RADIUS** | Remote Authentication Dial-In User Service | Central authentication for Wi-Fi, VPN and network access. |
| **802.1X** |  | IEEE standard for port-based network access control: authenticate before you get network. |
| **mDNS** | Multicast DNS | Name resolution without a DNS server in the local network (.local names). |
| **UPnP** | Universal Plug and Play | Lets devices open router ports by themselves. What could possibly go wrong? |
| **IPsec** | IP Security | Encrypts and authenticates IP packets - classic site-to-site VPN technology. |
| **WireGuard** |  | Lean, modern VPN protocol with a very small code base. |
| **OSI model** | Open Systems Interconnection model | 7 layers: Physical, Data Link, Network, Transport, Session, Presentation, Application. Layer 8 is the user. |
| **3-way handshake** |  | TCP connection setup: SYN, SYN-ACK, ACK. |
| **SYN flood** |  | Attack that sends masses of TCP SYN packets to exhaust the server's connection table. |
| **Ping** |  | Sends ICMP echo requests to check if a host is reachable. Named after sonar. |
| **Traceroute** |  | Shows the hops a packet takes to its destination by increasing the TTL step by step. |
| **127.0.0.1** | localhost | Loopback address - the computer talking to itself. |
| **0.0.0.0** |  | Means "any address" for a listening service, or "no address" in other contexts. |
| **RFC 1918** |  | Private IPv4 ranges: 10.0.0.0/8, 172.16.0.0/12 and 192.168.0.0/16. |
| **169.254.x.x** | APIPA | Link-local address a client gives itself when no DHCP server answers. Usually bad news. |
| **Broadcast** |  | One-to-all transmission in a network segment. |
| **Multicast** |  | One-to-many transmission to a group of interested receivers. |
| **Anycast** |  | Several servers share one IP address; you reach the nearest one. |
| **FQDN** | Fully Qualified Domain Name | Complete domain name like server01.example.com. |
| **TLD** | Top-Level Domain | The last part of a domain name: .com, .de, .org, .nerd (not yet). |
| **A record** |  | DNS record that maps a name to an IPv4 address. |
| **AAAA record** |  | DNS record that maps a name to an IPv6 address. Four A's for four times the bits. |
| **CNAME** | Canonical Name | DNS alias pointing from one name to another. |
| **MX record** | Mail Exchanger | DNS record that names the mail servers of a domain. |
| **TXT record** |  | DNS record with free text - used for SPF, DKIM, DMARC and domain verification. |
| **PTR record** | Pointer | Reverse DNS: maps an IP address back to a name. |
| **SOA** | Start of Authority | DNS record with the master data of a zone (serial number, timers). |
| **DoH** | DNS over HTTPS | DNS queries encrypted inside HTTPS. |
| **DNSSEC** | DNS Security Extensions | Signs DNS records so answers can't be forged. |
| **ISP** | Internet Service Provider | The company that connects you to the internet. |
| **FTTH** | Fiber To The Home | Fiber optic cable directly into your home. |
| **DSL** | Digital Subscriber Line | Internet over copper telephone lines. |

## E-mail

| Term | Long form | Explanation |
|---|---|---|
| **SMTP** | Simple Mail Transfer Protocol | Sends and relays e-mail between servers. Simple. Allegedly. |
| **ESMTP** | Extended SMTP | SMTP with extensions like authentication, STARTTLS and size limits. |
| **IMAP** | Internet Message Access Protocol | Accesses mail on the server - folders and status stay synchronized on all devices. |
| **POP3** | Post Office Protocol 3 | Downloads mail from the server, usually deleting it there. Retro. |
| **STARTTLS** |  | Upgrades an existing plain connection to an encrypted one. |
| **SMTPS** |  | SMTP over implicit TLS, usually on port 465. |
| **Submission** |  | Mail submission by clients on port 587, normally with STARTTLS and authentication. |
| **MTA** | Mail Transfer Agent | Server software that transports mail (Postfix, Exchange, Exim...). |
| **MUA** | Mail User Agent | Your e-mail program. |
| **MDA** | Mail Delivery Agent | Delivers mail into the recipient's mailbox. |
| **SPF** | Sender Policy Framework | DNS record listing which servers may send mail for a domain. |
| **DKIM** | DomainKeys Identified Mail | Cryptographic signature of mails, public key published in DNS. |
| **DMARC** | Domain-based Message Authentication, Reporting and Conformance | Policy for what happens when SPF/DKIM fail, plus reports. |
| **ARC** | Authenticated Received Chain | Keeps authentication results intact across forwarders and mailing lists. |
| **MTA-STS** | MTA Strict Transport Security | Forces encrypted transport between mail servers. |
| **Bounce** | NDR | Non-delivery report: your mail could not be delivered. |
| **Greylisting** |  | Temporarily rejects mail from unknown senders. Real servers retry, many spammers don't. |
| **DNSBL** | DNS-based Blackhole List | Lists of IP addresses known for spam, queried via DNS. |
| **Open relay** |  | Mail server that forwards mail from anyone to anyone. Spammers love it. |
| **Ham** |  | Legitimate mail - the opposite of spam. |
| **S/MIME** | Secure/Multipurpose Internet Mail Extensions | Encrypts and signs mail with X.509 certificates. |
| **PGP** | Pretty Good Privacy | Encryption and signing of mail with a web of trust. |
| **MIME** | Multipurpose Internet Mail Extensions | Lets mails carry attachments, HTML and non-ASCII text. |
| **BCC** | Blind Carbon Copy | Hidden recipients. Use it for mass mails, or regret it. |
| **Reply-all storm** |  | One mail to a huge list, followed by hundreds of "please remove me" replies to everyone. |
| **SMTP 220** | Service ready | The mail server greets you and is ready. |
| **SMTP 250** | OK | Requested mail action completed. |
| **SMTP 354** | Start mail input | Send the message now, end it with a line containing only a dot. |
| **SMTP 421** | Service not available | The server is closing the connection - try again later. |
| **SMTP 450** | Mailbox unavailable | Temporary failure, e.g. greylisting or a busy mailbox. |
| **SMTP 530** | Authentication required | Log in first, then send. |
| **SMTP 535** | Authentication failed | Wrong username or password. Or an app password is needed. |
| **SMTP 550** | Mailbox unavailable | Permanent failure: user unknown, or rejected by policy. |
| **SMTP 552** | Storage exceeded | The recipient's mailbox is full or the message is too big. |
| **SMTP 554** | Transaction failed | Rejected, often because of spam filtering or a blacklisted IP. |

## Web & APIs

| Term | Long form | Explanation |
|---|---|---|
| **HTML** | HyperText Markup Language | Describes the structure of web pages. Not a programming language. Fight me. |
| **CSS** | Cascading Style Sheets | Describes how web pages look. Centering a div is a rite of passage. |
| **JS** | JavaScript | The programming language of the browser. Has nothing to do with Java. |
| **DOM** | Document Object Model | Tree representation of a web page that scripts can manipulate. |
| **URL** | Uniform Resource Locator | A web address: scheme, host, path, query and fragment. |
| **URI** | Uniform Resource Identifier | Generic identifier for a resource. Every URL is a URI. |
| **HTTP** | HyperText Transfer Protocol | The request/response protocol of the web. |
| **HTTPS** | HTTP Secure | HTTP over TLS - the padlock in the address bar. |
| **HTTP/2** |  | Binary HTTP with multiplexing of many requests over one connection. |
| **HTTP/3** |  | HTTP over QUIC, which runs on UDP instead of TCP. |
| **QUIC** |  | Transport protocol on UDP with built-in encryption and faster connection setup. |
| **REST** | Representational State Transfer | API style using URLs as resources and HTTP methods as verbs. |
| **SOAP** | Simple Object Access Protocol | XML-based API protocol. Neither simple nor soap. |
| **GraphQL** |  | Query language for APIs - the client asks for exactly the fields it needs. |
| **JSON** | JavaScript Object Notation | Lightweight text format for structured data: {"answer": 42}. |
| **XML** | Extensible Markup Language | Structured data with lots of angle brackets. |
| **YAML** | YAML Ain't Markup Language | Human-friendly data format where whitespace really matters. |
| **CSV** | Comma-Separated Values | Simple table format. Unless the separator is a semicolon. Or a tab. |
| **API** | Application Programming Interface | Defined interface through which programs talk to each other. |
| **Webhook** |  | HTTP callback: a service calls your URL when something happens. |
| **WebSocket** |  | Full-duplex connection between browser and server over a single TCP connection. |
| **AJAX** | Asynchronous JavaScript and XML | Loading data in the background without reloading the page. |
| **CORS** | Cross-Origin Resource Sharing | Browser rules that decide which other origins may read a response. |
| **CDN** | Content Delivery Network | Distributed servers that deliver content from a location near the user. |
| **SPA** | Single-Page Application | Web app that loads once and then rewrites the page with JavaScript. |
| **PWA** | Progressive Web App | Web app that can be installed and work offline like a native app. |
| **SEO** | Search Engine Optimization | Making pages rank higher in search results. |
| **CMS** | Content Management System | Software to manage website content, e.g. WordPress. |
| **WYSIWYG** | What You See Is What You Get | Editor that shows content as it will look. Usually. |
| **Cookie** |  | Small piece of data the browser stores for a website - and sends back on each request. |
| **Session** |  | Server-side state that identifies a user across several requests. |
| **Cache** |  | Fast storage for data that will probably be needed again. One of the two hard problems. |
| **User agent** |  | The browser or client - and the string it uses to identify itself. |
| **GET** |  | HTTP method to read a resource. Should not change anything. |
| **POST** |  | HTTP method to send data to the server, e.g. a form. |
| **PUT** |  | HTTP method to create or replace a resource completely. |
| **PATCH** |  | HTTP method to change parts of a resource. |
| **DELETE** |  | HTTP method to delete a resource. Bold. |
| **HEAD** |  | Like GET, but only returns the headers. |
| **OPTIONS** |  | Asks which methods are allowed - used for CORS preflight requests. |
| **Idempotent** |  | Doing it twice has the same effect as doing it once (GET, PUT, DELETE). |
| **CAPTCHA** | Completely Automated Public Turing test to tell Computers and Humans Apart | Click all the traffic lights. |
| **robots.txt** |  | File that tells web crawlers which pages they should not crawl. A polite request, not a lock. |
| **Favicon** |  | The small icon in the browser tab. |
| **Lorem ipsum** |  | Placeholder text from a scrambled Cicero passage. Dolor sit amet. |
| **&lt;blink&gt;** |  | Ancient HTML tag that made text blink. Removed from browsers for the sake of humanity. |
| **&lt;marquee&gt;** |  | Ancient HTML tag that scrolled text across the page. The 90s called. |
| **WASM** | WebAssembly | Binary instruction format that runs compiled code in the browser at near-native speed. |
| **JWT** | JSON Web Token | Signed token with claims, used for authentication between services. |
| **OAuth 2.0** |  | Authorization framework: an app gets limited access without knowing your password. |
| **OIDC** | OpenID Connect | Identity layer on top of OAuth 2.0 - "Sign in with...". |
| **MIME type** |  | Media type like text/html or image/png that tells what kind of data is sent. |
| **UTF-8** |  | Variable-length Unicode encoding, compatible with ASCII. Encodes the whole world. |
| **Unicode** |  | Standard that assigns a number to every character of every script. And to emoji. |
| **ASCII** | American Standard Code for Information Interchange | 7-bit character set from 1963: 128 characters. |
| **Base64** |  | Encodes binary data as text with 64 characters. Not encryption! |
| **Mojibake** |  | Garbled text from a wrong character encoding: "MÃ¼ller" instead of "Müller". |

## Security

| Term | Long form | Explanation |
|---|---|---|
| **TLS** | Transport Layer Security | Encrypts connections - the S in HTTPS. |
| **SSL** | Secure Sockets Layer | Predecessor of TLS. Broken, deprecated, but the name lives on forever. |
| **CA** | Certificate Authority | Issues and signs digital certificates. |
| **PKI** | Public Key Infrastructure | Everything needed to issue, manage and revoke certificates. |
| **X.509** |  | Standard format for public key certificates. |
| **CSR** | Certificate Signing Request | Request to a CA to issue a certificate for your key. |
| **OCSP** | Online Certificate Status Protocol | Checks online if a certificate has been revoked. |
| **HSTS** | HTTP Strict Transport Security | Tells browsers to use only HTTPS for a site. |
| **MFA** | Multi-Factor Authentication | Something you know, have and/or are. Turn it on. Now. |
| **2FA** | Two-Factor Authentication | Login with two different factors, e.g. password plus app code. |
| **TOTP** | Time-based One-Time Password | Six digits that change every 30 seconds. |
| **FIDO2** |  | Standard for phishing-resistant login with hardware keys or passkeys. |
| **Passkey** |  | Passwordless login with a key pair stored on your device. |
| **SSO** | Single Sign-On | Log in once, access many applications. |
| **SAML** | Security Assertion Markup Language | XML-based standard for single sign-on. |
| **RBAC** | Role-Based Access Control | Permissions are assigned to roles, users get roles. |
| **Least privilege** |  | Give every account only the rights it really needs. No, not Domain Admin. |
| **Zero Trust** |  | Never trust, always verify - no implicit trust based on network location. |
| **Phishing** |  | Fraudulent messages that try to steal credentials or money. |
| **Spear phishing** |  | Phishing tailored to one specific person or organization. |
| **Social engineering** |  | Hacking humans instead of computers. |
| **Malware** |  | Malicious software - umbrella term for viruses, trojans, worms and friends. |
| **Ransomware** |  | Malware that encrypts your data and demands ransom. Backups are the antidote. |
| **Trojan** |  | Malware disguised as something useful. |
| **Worm** |  | Malware that spreads by itself across networks. |
| **Rootkit** |  | Malware that hides deep in the system to stay invisible. |
| **Keylogger** |  | Records every keystroke. |
| **Botnet** |  | Network of compromised computers controlled by an attacker. |
| **DDoS** | Distributed Denial of Service | Many systems flood a target until it gives up. |
| **MITM** | Man-in-the-Middle | Attacker secretly sits between two communicating parties. |
| **XSS** | Cross-Site Scripting | Injecting script code into web pages viewed by other users. |
| **CSRF** | Cross-Site Request Forgery | Tricks a logged-in browser into sending unwanted requests. |
| **SQLi** | SQL Injection | Injecting SQL through user input. Sanitize your inputs! |
| **RCE** | Remote Code Execution | An attacker can run code on your system remotely. Worst case. |
| **Zero-day** |  | Vulnerability that is exploited before a patch exists. |
| **CVE** | Common Vulnerabilities and Exposures | Public ID for known vulnerabilities, e.g. CVE-2014-0160 (Heartbleed). |
| **CVSS** | Common Vulnerability Scoring System | Severity score of a vulnerability from 0.0 to 10.0. |
| **Exploit** |  | Code or technique that takes advantage of a vulnerability. |
| **Patch** |  | Update that fixes bugs or security holes. Patch Tuesday is every second Tuesday of the month. |
| **Pentest** | Penetration test | Authorized simulated attack to find weaknesses. |
| **Red team** |  | Attackers in a security exercise. The blue team defends. |
| **SIEM** | Security Information and Event Management | Collects and correlates logs to detect attacks. |
| **SOC** | Security Operations Center | Team that monitors and responds to security incidents. |
| **EDR** | Endpoint Detection and Response | Monitors endpoints for suspicious behavior and reacts. |
| **IDS** | Intrusion Detection System | Detects attacks in network traffic or on hosts. |
| **IPS** | Intrusion Prevention System | Like an IDS, but also blocks. |
| **WAF** | Web Application Firewall | Filters attacks like SQL injection and XSS in front of web apps. |
| **Honeypot** |  | Decoy system that attracts attackers and records what they do. |
| **Hash** |  | One-way function producing a fixed-size fingerprint of data. |
| **Salt** |  | Random value added to a password before hashing, so equal passwords get different hashes. |
| **AES** | Advanced Encryption Standard | Symmetric block cipher - the workhorse of modern encryption. |
| **RSA** | Rivest-Shamir-Adleman | Asymmetric crypto based on the difficulty of factoring large numbers. |
| **SHA-256** | Secure Hash Algorithm | 256-bit hash function used everywhere, from TLS to Bitcoin. |
| **MD5** | Message Digest 5 | Old hash function. Broken for security purposes. Still fine as a checksum. |
| **Brute force** |  | Trying every possible combination until one works. |
| **Rainbow table** |  | Precomputed hash table for cracking passwords. Defeated by salt. |
| **Credential stuffing** |  | Trying leaked username/password pairs on other services. |
| **Sandbox** |  | Isolated environment in which untrusted code can run safely. |
| **GDPR** | General Data Protection Regulation | EU regulation on the protection of personal data. |
| **NIS2** |  | EU directive with cybersecurity requirements for essential and important entities. |
| **Heartbleed** |  | Famous 2014 OpenSSL bug that leaked server memory. |

## Hardware

| Term | Long form | Explanation |
|---|---|---|
| **CPU** | Central Processing Unit | The processor. The brain of the computer. |
| **GPU** | Graphics Processing Unit | Massively parallel processor for graphics - and AI. |
| **NPU** | Neural Processing Unit | Processor specialized in AI workloads. |
| **APU** | Accelerated Processing Unit | CPU and GPU on one chip. |
| **RAM** | Random Access Memory | Fast, volatile main memory. Forgets everything without power. |
| **ROM** | Read-Only Memory | Non-volatile memory. Today mostly flash and not so read-only anymore. |
| **DDR5** | Double Data Rate 5 | Current generation of PC main memory. |
| **ECC** | Error-Correcting Code | Memory that detects and corrects bit errors. Servers love it. |
| **SSD** | Solid-State Drive | Storage without moving parts, based on flash memory. |
| **HDD** | Hard Disk Drive | Spinning magnetic disks. Click of death included. |
| **NVMe** | Non-Volatile Memory Express | Protocol for very fast SSDs over PCIe. |
| **M.2** |  | Small form factor for SSDs and expansion cards. |
| **SATA** | Serial ATA | Interface for disks and SSDs, up to 6 Gbit/s. |
| **SAS** | Serial Attached SCSI | Server interface for disks. |
| **PCIe** | Peripheral Component Interconnect Express | Fast serial expansion bus for GPUs, SSDs and NICs. |
| **USB** | Universal Serial Bus | You need three tries to plug it in. Quantum physics. |
| **USB-C** |  | Reversible connector. Which protocols it supports is a surprise every time. |
| **Thunderbolt** |  | High-speed interface for data, video and power over USB-C. |
| **HDMI** | High-Definition Multimedia Interface | Digital audio and video connection. |
| **DP** | DisplayPort | Digital display interface, popular for PC monitors. |
| **VGA** | Video Graphics Array | Analog video connector from 1987. Blue, 15 pins, screws you never tighten. |
| **BIOS** | Basic Input/Output System | Classic PC firmware that starts the computer. |
| **UEFI** | Unified Extensible Firmware Interface | Modern replacement for the BIOS, with Secure Boot. |
| **CMOS** | Complementary Metal-Oxide-Semiconductor | Chip technology - and the battery-backed BIOS settings memory. |
| **POST** | Power-On Self-Test | Hardware check right after power-on. Beep. |
| **Beep codes** |  | Speaker beeps during POST that tell you which hardware is broken. |
| **TPM** | Trusted Platform Module | Security chip for keys, BitLocker and measured boot. |
| **PSU** | Power Supply Unit | Turns wall power into what the computer needs. Don't buy the cheapest one. |
| **UPS** | Uninterruptible Power Supply | Battery backup that keeps servers running during power failures. |
| **KVM** | Keyboard, Video, Mouse | Switch to control several computers with one set of input devices. |
| **NIC** | Network Interface Card | Network adapter. |
| **RJ45** |  | 8-pin connector for twisted-pair network cables. |
| **SoC** | System on a Chip | CPU, GPU, memory controller and more on one chip. |
| **FPGA** | Field-Programmable Gate Array | Chip whose logic can be reprogrammed after manufacturing. |
| **ASIC** | Application-Specific Integrated Circuit | Chip designed for exactly one task. |
| **IOPS** | Input/Output Operations Per Second | Performance metric for storage. |
| **MTBF** | Mean Time Between Failures | Statistical average operating time between failures. |
| **SMT** | Simultaneous Multithreading | One physical core runs two threads at once. |
| **L1 cache** |  | Smallest and fastest CPU cache, right next to the cores. L2 and L3 are bigger and slower. |
| **Overclocking** |  | Running hardware faster than specified. Smells like magic smoke. |
| **Thermal paste** |  | Fills microscopic gaps between CPU and cooler. Pea-sized, not a whole tube. |
| **IRQ** | Interrupt Request | Signal from hardware that the CPU must handle something now. |
| **DMA** | Direct Memory Access | Devices write directly into RAM without bothering the CPU. |
| **Firmware** |  | Software baked into hardware. |
| **S.M.A.R.T.** | Self-Monitoring, Analysis and Reporting Technology | Health data of disks and SSDs. |
| **Floppy disk** |  | Magnetic disk from the past. Lives on as the "Save" icon. |
| **Turbo button** |  | 90s PC button that made the computer... slower when pressed off. For old games. |

## Operating systems & Windows

| Term | Long form | Explanation |
|---|---|---|
| **OS** | Operating System | Software that manages hardware and runs programs. |
| **Kernel** |  | Core of the operating system with full hardware access. |
| **BSOD** | Blue Screen of Death | Windows stop error. Time for a coffee and a memory dump. |
| **Kernel panic** |  | Fatal error in the kernel on Unix-like systems. The penguin gives up. |
| **Registry** |  | Hierarchical configuration database of Windows. Here be dragons. |
| **HKLM** | HKEY\_LOCAL\_MACHINE | Registry hive with computer-wide settings. |
| **HKCU** | HKEY\_CURRENT\_USER | Registry hive with settings of the logged-on user. |
| **NTFS** | New Technology File System | Standard Windows file system with permissions and journaling. |
| **FAT32** | File Allocation Table 32 | Ancient file system. Max file size 4 GB minus 1 byte. |
| **exFAT** | Extended FAT | FAT for flash media without the 4 GB limit. |
| **ReFS** | Resilient File System | Windows file system for servers with integrity checks. |
| **ext4** | Fourth extended filesystem | Common Linux file system. |
| **AD** | Active Directory | Microsoft's directory service for users, computers and policies. |
| **DC** | Domain Controller | Server that runs Active Directory and authenticates users. |
| **OU** | Organizational Unit | Container in Active Directory to organize objects and apply policies. |
| **GPO** | Group Policy Object | Centrally managed settings for computers and users in AD. |
| **FSMO** | Flexible Single Master Operations | Five special roles held by specific domain controllers. |
| **SID** | Security Identifier | Unique ID of a user, group or computer in Windows. |
| **GUID** | Globally Unique Identifier | 128-bit ID like {21EC2020-3AEA-1069-A2DD-08002B30309D}. |
| **UAC** | User Account Control | "Do you want to allow this app to make changes to your device?" |
| **PowerShell** |  | Object-oriented shell and scripting language for Windows (and more). |
| **CMD** | Command Prompt | The classic Windows command line. C:\&gt; forever. |
| **WSL** | Windows Subsystem for Linux | Runs Linux right inside Windows. |
| **Event Viewer** |  | Windows tool to read event logs. The first place to look when things break. |
| **Event ID 41** | Kernel-Power | The system rebooted without cleanly shutting down first. |
| **Event ID 1074** |  | A process or user initiated a shutdown or restart - including who and why. |
| **Event ID 4624** |  | Security log: an account successfully logged on. |
| **Event ID 4625** |  | Security log: an account failed to log on. |
| **Event ID 4740** |  | Security log: a user account was locked out. |
| **Event ID 6008** |  | The previous system shutdown was unexpected. |
| **Driver** |  | Software that lets the OS talk to a piece of hardware. |
| **Service** |  | Background program in Windows. Called a daemon in Unix. |
| **Daemon** |  | Background process on Unix-like systems, e.g. sshd or crond. |
| **Process** |  | A running program with its own memory space. |
| **Thread** |  | Unit of execution inside a process. Many threads, many problems. |
| **Pagefile** |  | Disk space Windows uses as extra virtual memory. Swap in Linux. |
| **Safe Mode** |  | Boot mode with minimal drivers and services for troubleshooting. |
| **sfc /scannow** | System File Checker | Checks and repairs protected Windows system files. |
| **DISM** | Deployment Image Servicing and Management | Repairs and services Windows images. |
| **chkdsk** | Check Disk | Checks and repairs file system errors. |
| **VSS** | Volume Shadow Copy Service | Creates consistent snapshots of volumes while they are in use. |
| **Hyper-V** |  | Microsoft's hypervisor for virtual machines. |
| **WSUS** | Windows Server Update Services | Central management of Windows updates in a network. |
| **Intune** |  | Microsoft's cloud service for device management (MDM). |
| **Entra ID** |  | Microsoft's cloud identity service, formerly Azure Active Directory. |
| **MDM** | Mobile Device Management | Central management of smartphones, tablets and laptops. |
| **RDS** | Remote Desktop Services | Many users work on one Windows server via RDP. |
| **DLL** | Dynamic-Link Library | Shared code library. Welcome to DLL hell. |
| **EXE** | Executable | Windows program file. Starts with the letters MZ. |
| **MSI** | Microsoft Installer | Windows installer package format. |
| **SCR** | Screen saver file | A screen saver is just an .exe with a different extension. Like this one. |
| **systemd** |  | Init system and service manager of most Linux distributions. |
| **root** |  | The superuser on Unix-like systems. With great power comes great responsibility. |
| **sudo** | Substitute user do | Run a command as root. sudo make me a sandwich. |
| **cron** |  | Unix scheduler for recurring tasks. |
| **POSIX** | Portable Operating System Interface | Standard for Unix-compatible operating systems. |
| **Linux** |  | Free Unix-like kernel, started by Linus Torvalds in 1991 as "just a hobby". |
| **Ctrl+Alt+Del** |  | Three-finger salute. Reboot, task manager or secure login - depending on the decade. |
| **Alt+F4** |  | Closes the active window. Not a cheat code for free items. |
| **Reboot** |  | Have you tried turning it off and on again? |

## Programming

| Term | Long form | Explanation |
|---|---|---|
| **SDK** | Software Development Kit | Tools, libraries and docs to build software for a platform. |
| **IDE** | Integrated Development Environment | Editor, compiler and debugger in one application. |
| **CLI** | Command-Line Interface | Text-based interface. Real nerds don't need a mouse. |
| **GUI** | Graphical User Interface | Windows, buttons and a mouse pointer. |
| **TUI** | Text User Interface | Graphical-ish interface made of text characters. |
| **OOP** | Object-Oriented Programming | Code organized in objects with data and behavior. |
| **CRUD** | Create, Read, Update, Delete | The four basic operations on data. |
| **DRY** | Don't Repeat Yourself | Every piece of knowledge should exist only once. |
| **KISS** | Keep It Simple, Stupid | Simplicity should be a key goal in design. |
| **YAGNI** | You Aren't Gonna Need It | Don't build features until you actually need them. |
| **SOLID** |  | Five principles of object-oriented design by Robert C. Martin. |
| **MVC** | Model-View-Controller | Architecture pattern separating data, display and logic. |
| **ORM** | Object-Relational Mapping | Maps database tables to objects in code. |
| **Regex** | Regular expression | Pattern language for text. Now you have two problems. |
| **Git** |  | Distributed version control system, written by Linus Torvalds in 2005. |
| **Commit** |  | Saved snapshot of changes in version control. |
| **Branch** |  | Independent line of development in version control. |
| **Merge** |  | Combining changes from different branches. Conflicts included. |
| **Rebase** |  | Replaying commits on top of another base. Rewrites history. |
| **Pull request** |  | Request to merge changes, usually with code review. |
| **Fork** |  | Your own copy of somebody else's repository. |
| **CI/CD** | Continuous Integration / Continuous Delivery | Automatically build, test and deploy every change. |
| **DevOps** |  | Culture and practices that bring development and operations together. |
| **Unit test** |  | Automated test of a small piece of code in isolation. |
| **TDD** | Test-Driven Development | Write the test first, then the code. Red, green, refactor. |
| **Refactoring** |  | Improving code structure without changing its behavior. |
| **Technical debt** |  | Shortcuts taken today that cost extra work tomorrow. With interest. |
| **Bug** |  | Error in software. The first real one was a moth in the Harvard Mark II in 1947. |
| **Debugger** |  | Tool to step through running code and inspect its state. |
| **Breakpoint** |  | Marker where the debugger pauses program execution. |
| **Stack trace** |  | List of function calls that led to an error. |
| **Null pointer** |  | Pointer to nothing. Tony Hoare called it his "billion-dollar mistake". |
| **NaN** | Not a Number | Floating-point result of undefined operations like 0/0. NaN != NaN. |
| **Off-by-one error** |  | Loop runs one time too many or too few. One of the two hard problems in computer science. |
| **Race condition** |  | Result depends on the timing of concurrent operations. Works on Tuesdays. |
| **Deadlock** |  | Two threads wait for each other forever. |
| **Memory leak** |  | Memory that is allocated but never released. |
| **Buffer overflow** |  | Writing beyond the end of a buffer. Classic source of security holes. |
| **Stack overflow** |  | The call stack runs out of space - usually endless recursion. Also a famous website. |
| **Heap** |  | Memory area for dynamic allocations. |
| **Recursion** |  | See: Recursion. |
| **Big O** |  | Notation for algorithm complexity: O(1), O(log n), O(n), O(n^2)... |
| **Compiler** |  | Translates source code into machine code. |
| **Interpreter** |  | Executes source code directly, line by line. |
| **JIT** | Just-In-Time compilation | Compiles code at runtime for speed. |
| **GC** | Garbage Collection | Automatic memory management that frees unused objects. |
| **SemVer** | Semantic Versioning | MAJOR.MINOR.PATCH - breaking.feature.fix. |
| **Linter** |  | Tool that checks code for errors and style problems. |
| **Spaghetti code** |  | Tangled code without structure. Delicious, but not maintainable. |
| **Magic number** |  | Unexplained constant in code. Why 42? Nobody knows. |
| **Hello, World!** |  | The first program in every programming language since 1978. |
| **foo, bar** |  | Placeholder names in examples. Then comes baz, qux, quux... |
| **Rubber duck debugging** |  | Explain your code line by line to a rubber duck. The duck finds the bug. |
| **Heisenbug** |  | A bug that disappears when you try to observe it. |
| **Schrödinbug** |  | A bug that only shows up after someone reads the code and realizes it never should have worked. |
| **Yak shaving** |  | A chain of side tasks you must do before you can do the actual task. |
| **Bikeshedding** |  | Endless discussion about trivial details while big decisions pass quickly. |
| **Undefined behavior** |  | The C/C++ standard says nothing - the program may do anything, including demons flying out of your nose. |
| **Endianness** |  | Byte order: big-endian (most significant byte first) or little-endian. |
| **Integer overflow** |  | A number gets too big for its data type and wraps around. |
| **Boolean** |  | True or false. Named after George Boole. |
| **Monorepo** |  | One repository for many projects. |
| **Dependency hell** |  | When your dependencies need incompatible versions of their dependencies. |
| **Code review** |  | Others read your code before it is merged. Four eyes see more than two. |
| **LGTM** | Looks Good To Me | Approval in code reviews. Sometimes given without reading. |
| **Feature flag** |  | Switch to turn features on or off without a new deployment. |

## Cloud & virtualization

| Term | Long form | Explanation |
|---|---|---|
| **IaaS** | Infrastructure as a Service | Rent virtual machines, storage and networks. |
| **PaaS** | Platform as a Service | Rent a platform to run your apps - no server management. |
| **SaaS** | Software as a Service | Use software in the browser, someone else runs it. |
| **Serverless** |  | There are still servers. You just don't see them. |
| **FaaS** | Function as a Service | Small functions run on demand and are billed per call. |
| **VM** | Virtual Machine | A computer simulated in software. |
| **Hypervisor** |  | Software that runs virtual machines (Hyper-V, VMware ESXi, KVM). |
| **Container** |  | Lightweight isolated environment that shares the host kernel. |
| **Docker** |  | Popular platform for building and running containers. |
| **Kubernetes** | K8s | Orchestrates containers across clusters. The 8 stands for eight letters. |
| **Pod** |  | Smallest deployable unit in Kubernetes - one or more containers. |
| **Microservices** |  | Application split into many small independent services. |
| **IaC** | Infrastructure as Code | Infrastructure defined in files and versioned like code. |
| **SLA** | Service Level Agreement | Contractual promise about availability and response times. |
| **SLO** | Service Level Objective | Internal target value, e.g. 99.9 % availability. |
| **RTO** | Recovery Time Objective | How long a recovery may take. |
| **RPO** | Recovery Point Objective | How much data loss is acceptable, measured in time. |
| **HA** | High Availability | Systems designed to keep running when components fail. |
| **DR** | Disaster Recovery | Plans and systems to recover from a catastrophe. |
| **Failover** |  | Automatic switch to a standby system when the primary fails. |
| **Cluster** |  | Group of servers working together as one system. |
| **Edge computing** |  | Processing data close to where it is created instead of in a central data center. |
| **Multi-tenant** |  | One installation serves several customers, separated from each other. |
| **Auto-scaling** |  | Automatically adding or removing resources depending on load. |
| **Availability zone** |  | Physically separate data center within a cloud region. |
| **Object storage** |  | Stores data as objects with metadata in a flat namespace, accessed via HTTP. |
| **VDI** | Virtual Desktop Infrastructure | Desktops run as VMs in the data center. |
| **Thin client** |  | Lean computer that mainly displays a remote session. |
| **Rack unit** | U | Height unit in server racks: 1U = 1.75 inches = 44.45 mm. |
| **Five nines** |  | 99.999 % availability - about 5 minutes of downtime per year. |
| **Blue-green deployment** |  | Two identical environments - switch traffic to the new one, switch back if it breaks. |
| **Canary release** |  | Roll out a new version to a small group of users first. |
| **Chaos engineering** |  | Breaking things on purpose to prove the system survives. |
| **Snapshot** |  | Point-in-time state of a VM or volume. Not a backup! |
| **P2V** | Physical to Virtual | Migrating a physical server into a virtual machine. |

## Data & storage

| Term | Long form | Explanation |
|---|---|---|
| **RAID** | Redundant Array of Independent Disks | Combines disks for speed and/or redundancy. RAID is not a backup. |
| **RAID 0** | Striping | Fast, but if one disk dies, all data dies. The 0 is the amount of redundancy. |
| **RAID 1** | Mirroring | Two disks with identical content. |
| **RAID 5** | Striping with distributed parity | Survives one failed disk. |
| **RAID 6** | Striping with double parity | Survives two failed disks. |
| **RAID 10** |  | Mirrors that are striped - fast and redundant. |
| **JBOD** | Just a Bunch Of Disks | Disks without RAID, used individually or concatenated. |
| **NAS** | Network Attached Storage | File server appliance in the network. |
| **SAN** | Storage Area Network | Dedicated network that provides block storage to servers. |
| **iSCSI** | Internet Small Computer System Interface | Block storage over an IP network. |
| **LUN** | Logical Unit Number | A block storage volume presented by a SAN. |
| **Backup** |  | Copy of data to restore after loss. Only a tested restore counts. |
| **3-2-1 rule** |  | 3 copies of your data, on 2 different media, 1 of them offsite. |
| **Incremental backup** |  | Only backs up changes since the last backup of any kind. |
| **Differential backup** |  | Backs up all changes since the last full backup. |
| **Deduplication** |  | Stores identical data blocks only once. |
| **Air gap** |  | Physically disconnected backup - unreachable for ransomware. |
| **Immutable backup** |  | Backup that cannot be changed or deleted for a defined period. |
| **LTO** | Linear Tape-Open | Magnetic tape format for backups and archives. Tape is not dead. |
| **SQL** | Structured Query Language | Language to query relational databases. SELECT \* FROM knowledge; |
| **NoSQL** |  | Databases without the classic relational table model. |
| **ACID** | Atomicity, Consistency, Isolation, Durability | Guarantees of reliable database transactions. |
| **CAP theorem** |  | A distributed system can only guarantee two of: Consistency, Availability, Partition tolerance. |
| **Primary key** |  | Unique identifier of a row in a table. |
| **Foreign key** |  | Reference to the primary key of another table. |
| **Index** |  | Data structure that speeds up searches in a database. |
| **JOIN** |  | Combines rows from two or more tables. |
| **Normalization** |  | Structuring tables to avoid redundancy. |
| **Bobby Tables** | Robert'); DROP TABLE Students;-- | The most famous lesson about SQL injection. |
| **ETL** | Extract, Transform, Load | Process to move data from sources into a data warehouse. |
| **Data lake** |  | Huge storage for raw data in any format. |
| **OLTP** | Online Transaction Processing | Many small, fast transactions. |
| **OLAP** | Online Analytical Processing | Complex analyses over large amounts of data. |
| **Checksum** |  | Small value computed from data to detect changes or errors. |
| **CRC** | Cyclic Redundancy Check | Checksum to detect transmission errors. |
| **Bit rot** |  | Slow, silent corruption of stored data. |
| **WORM** | Write Once, Read Many | Storage that cannot be modified after writing. |

## Errors & legends

| Term | Long form | Explanation |
|---|---|---|
| **Segmentation fault** |  | The program tried to access memory it does not own. Core dumped. |
| **Core dump** |  | Memory image of a crashed program, for post-mortem debugging. |
| **Guru Meditation** |  | The legendary Amiga error message. Software Failure. |
| **Abort, Retry, Fail?** |  | Classic DOS question with no good answer. |
| **PC LOAD LETTER** |  | Cryptic printer message meaning "Paper cassette: load letter-size paper". |
| **lp0 on fire** |  | Real Linux printer error message. The printer is (probably) not actually on fire. |
| **Keyboard not found** |  | "Keyboard not found. Press F1 to continue." - classic BIOS logic. |
| **Not a typewriter** | ENOTTY | Unix error for an inappropriate ioctl. Confusing since the 1970s. |
| **0x80070005** | E\_ACCESSDENIED | Windows error: access is denied. |
| **0xC0000005** | Access violation | The Windows version of a segmentation fault. |
| **0x0000007B** | INACCESSIBLE\_BOOT\_DEVICE | Windows cannot access the boot disk - often a storage driver problem. |
| **IRQL\_NOT\_LESS\_OR\_EQUAL** |  | Stop code: a driver accessed memory at a too-high interrupt level. |
| **CRITICAL\_PROCESS\_DIED** |  | Stop code: a process essential for Windows has terminated. |
| **ERR\_CONNECTION\_REFUSED** |  | Browser: the server actively refused the connection - nothing listens on that port. |
| **ERR\_NAME\_NOT\_RESOLVED** |  | Browser: the domain name could not be resolved. It's always DNS. |
| **DNS\_PROBE\_FINISHED\_NXDOMAIN** |  | Browser: the domain does not exist (NXDOMAIN). |
| **ERR\_CERT\_DATE\_INVALID** |  | Browser: the certificate has expired. Or your clock is wrong. |
| **ENOENT** | Error NO ENTry | Unix error: no such file or directory. |
| **EACCES** |  | Unix error: permission denied. |
| **ECONNREFUSED** |  | Unix error: connection refused. |
| **ETIMEDOUT** |  | Unix error: connection timed out. |
| **EADDRINUSE** |  | Unix error: address already in use - another process has the port. |
| **ENOSPC** |  | Unix error: no space left on device. |
| **Exit code 0** |  | Success. In the shell, 0 means true and everything else means trouble. |
| **SIGTERM** | Signal 15 | Politely asks a process to terminate. |
| **SIGKILL** | Signal 9 | Kills a process immediately. No questions, no cleanup. |
| **SIGSEGV** | Signal 11 | Sent to a process on a segmentation fault. |
| **OOM killer** | Out Of Memory killer | Linux kernel feature that kills processes when RAM runs out. |
| **NullPointerException** |  | Java's way of saying you tried to use something that is not there. |
| **General protection fault** |  | CPU exception when a program violates memory protection. |
| **Divide by zero** |  | Mathematically undefined. CPUs throw an exception, the universe stays intact. |
| **Unhandled exception** |  | An error occurred and nobody caught it. |
| **Syntax error** |  | Your code violates the grammar of the language. Missing semicolon on line 42. |
| **Task failed successfully** |  | A real-world error message that is both a success and a failure. |
| **It's not a bug** |  | ...it's a feature. The oldest excuse in software development. |
| **Works on my machine** |  | The developer's eternal defense. Solution: ship the machine (containers). |
| **It's always DNS** |  | Even when it's not DNS, it's DNS. |
| **Y2K** | Year 2000 problem | Two-digit years: 99 + 1 = 00. The world survived thanks to a lot of work. |
| **Y2038** |  | On 19 January 2038, 32-bit Unix time overflows. Start patching. |
| **Magic smoke** |  | The smoke that makes electronics work. Once released, they stop working. |

## Units & numbers

| Term | Long form | Explanation |
|---|---|---|
| **Bit** | Binary digit | The smallest unit of information: 0 or 1. |
| **Byte** |  | 8 bits. Usually. Historically, bytes came in other sizes too. |
| **Nibble** |  | Half a byte: 4 bits, one hex digit. |
| **KB vs KiB** |  | Kilobyte = 1000 bytes, kibibyte = 1024 bytes. The reason your disk looks smaller. |
| **MiB** | Mebibyte | 1,048,576 bytes (2^20). |
| **GiB** | Gibibyte | 1,073,741,824 bytes (2^30). |
| **TB** | Terabyte | 10^12 bytes. Your 4 TB disk shows 3.63 TiB. Nobody stole anything. |
| **Mbit/s vs MB/s** |  | Megabits vs megabytes per second - divide by 8. 100 Mbit/s = 12.5 MB/s. |
| **Hz** | Hertz | Cycles per second. 3 GHz = 3 billion clock cycles per second. |
| **FLOPS** | Floating-point Operations Per Second | Measure of computing performance. |
| **DPI** | Dots Per Inch | Resolution of printers, scanners and mice. |
| **FPS** | Frames Per Second | How many images per second are displayed. |
| **Unix epoch** |  | 1 January 1970, 00:00:00 UTC. Second zero of Unix time. |
| **Hexadecimal** |  | Base 16: 0-9 and A-F. 0xFF = 255. |
| **Octal** |  | Base 8. Lives on in Unix permissions like chmod 755. |
| **Binary** |  | Base 2. There are 10 types of people: those who understand binary and those who don't. |
| **0xDEADBEEF** |  | Hex value used as a debug marker for uninitialized or freed memory. |
| **0xCAFEBABE** |  | Magic number at the start of every Java class file. |
| **0xBADC0FFEE0DDF00D** |  | Debug marker. Bad coffee, odd food. |
| **255** |  | The largest value of an unsigned byte (0xFF). |
| **65535** |  | The largest 16-bit unsigned value - and the highest TCP/UDP port number. |
| **2147483647** |  | The largest signed 32-bit integer (2^31 - 1). Watch out for overflows. |
| **1337** | leet | "Elite" in leetspeak. 1337 h4x0r. |
| **42** |  | The answer to the ultimate question of life, the universe and everything. |
| **0x2A** |  | 42 in hexadecimal. Coincidence? Definitely. |
| **Kilo, Mega, Giga, Tera** |  | 10^3, 10^6, 10^9, 10^12. Then Peta, Exa, Zetta, Yotta, Ronna, Quetta. |
| **Petabyte** |  | 10^15 bytes. About 500 billion pages of text. |

## Well-known ports

| Term | Long form | Explanation |
|---|---|---|
| **Port 20/21** | FTP | Data (20) and control (21) connection of FTP. |
| **Port 22** | SSH | Secure Shell, SFTP and SCP. |
| **Port 23** | Telnet | Unencrypted remote terminal. Close it. |
| **Port 25** | SMTP | Mail transfer between servers. |
| **Port 53** | DNS | Name resolution, UDP and TCP. |
| **Port 67/68** | DHCP | Server (67) and client (68). |
| **Port 69** | TFTP | Trivial File Transfer Protocol. Nice. |
| **Port 80** | HTTP | Unencrypted web traffic. |
| **Port 88** | Kerberos | Authentication in Active Directory. |
| **Port 110** | POP3 | Fetching mail, unencrypted. |
| **Port 123** | NTP | Time synchronization. |
| **Port 135** | RPC | Microsoft RPC endpoint mapper. |
| **Port 137-139** | NetBIOS | Old Windows network services. |
| **Port 143** | IMAP | Mail access, unencrypted or with STARTTLS. |
| **Port 161/162** | SNMP | Monitoring (161) and traps (162). |
| **Port 389** | LDAP | Directory access. |
| **Port 443** | HTTPS | Encrypted web traffic. Most of the internet. |
| **Port 445** | SMB | Windows file sharing. Never open it to the internet. |
| **Port 465** | SMTPS | Mail submission with implicit TLS. |
| **Port 514** | Syslog | Log messages over the network. |
| **Port 587** | Submission | Mail submission by clients with STARTTLS. |
| **Port 636** | LDAPS | LDAP over TLS. |
| **Port 993** | IMAPS | IMAP over TLS. |
| **Port 995** | POP3S | POP3 over TLS. |
| **Port 1433** | MS SQL | Microsoft SQL Server. |
| **Port 1883** | MQTT | Lightweight messaging for IoT. 8883 with TLS. |
| **Port 3306** | MySQL | MySQL and MariaDB databases. |
| **Port 3389** | RDP | Remote Desktop. Put it behind a VPN! |
| **Port 5060** | SIP | VoIP call signaling. |
| **Port 5432** | PostgreSQL | PostgreSQL database. |
| **Port 5900** | VNC | Remote screen sharing. |
| **Port 8080** | HTTP alternate | Popular port for proxies and dev servers. |
| **Port 31337** | eleet | Legendary hacker port, made famous by the Back Orifice trojan. |
| **Port 51820** | WireGuard | Default UDP port of WireGuard. |

## Shell & commands

| Term | Long form | Explanation |
|---|---|---|
| **ipconfig /all** |  | Shows the full IP configuration of all Windows network adapters. |
| **ipconfig /flushdns** |  | Clears the Windows DNS client cache. Fixes more than it should. |
| **nslookup** |  | Queries DNS servers - works on Windows and Unix. |
| **dig** | Domain Information Groper | The Unix power tool for DNS queries. |
| **tracert** |  | Windows version of traceroute. |
| **netstat -ano** |  | Shows connections and listening ports with process IDs. |
| **arp -a** |  | Shows the ARP cache: IP to MAC address mappings. |
| **route print** |  | Shows the Windows routing table. |
| **gpupdate /force** |  | Re-applies all group policies immediately. |
| **gpresult /r** |  | Shows which group policies were applied. |
| **whoami** |  | Prints the current user. Also an existential question. |
| **robocopy** | Robust File Copy | Windows tool for copying and mirroring large directory trees. |
| **Test-NetConnection** |  | PowerShell cmdlet to test ping and TCP ports. |
| **Get-Help** |  | PowerShell's built-in manual. Get-Help Get-Help. |
| **winget** |  | Windows package manager on the command line. |
| **grep** | Global Regular Expression Print | Searches text for patterns. |
| **sed** | Stream Editor | Edits text in pipelines, mostly search and replace. |
| **awk** |  | Text processing language named after Aho, Weinberger and Kernighan. |
| **cat** | Concatenate | Prints file contents. No felines involved. |
| **ls -la** |  | Lists all files with details, including hidden ones. |
| **chmod 777** |  | Gives everybody all permissions. Never the right answer. |
| **chown** | Change owner | Changes the owner of a file. |
| **rm -rf /** |  | Deletes everything. Do not try this at home. Or anywhere. |
| **kill -9** |  | Sends SIGKILL. The process doesn't even get to say goodbye. |
| **top** |  | Shows running processes and resource usage. htop with colors. |
| **tail -f** |  | Follows a log file live as new lines arrive. |
| **man** |  | Manual pages. RTFM starts here. |
| **ssh-keygen** |  | Creates an SSH key pair. |
| **curl** |  | Transfers data from or to URLs. Swiss army knife for HTTP. |
| **tar -xzf** |  | Extract a gzipped tarball. Nobody remembers the flags without looking. |
| **:q!** |  | How to exit Vim without saving. Millions of developers have searched for this. |
| **Ctrl+C** |  | Interrupts the running command in a terminal. Copies in a GUI. |
| **Ctrl+Z** |  | Suspends a process in Unix shells. Undo in a GUI. |
| **git blame** |  | Shows who last changed each line. Usually it was you. |
| **git push --force** |  | Overwrites remote history. With great power comes great colleague anger. |
| **2&gt;&1** |  | Redirects error output (stderr) to standard output (stdout). |
| **/dev/null** |  | The black hole of Unix. Write anything into it, nothing comes back. |
| **\| (pipe)** |  | Sends the output of one command as input to the next. The heart of Unix philosophy. |
| **Fork bomb** | :(){ :\|:& };: | A shell function that calls itself twice until the system drowns in processes. Don't run it. |

## Nerd culture & slang

| Term | Long form | Explanation |
|---|---|---|
| **AFK** | Away From Keyboard | Not at the computer right now. |
| **BRB** | Be Right Back | I'll be back in a moment. |
| **RTFM** | Read The Fine Manual | The answer is in the documentation. |
| **PEBKAC** | Problem Exists Between Keyboard And Chair | The user is the problem. |
| **PICNIC** | Problem In Chair, Not In Computer | Same as PEBKAC, but tastier. |
| **ID-10-T error** |  | Write it down and read it again. The user is an idiot. |
| **Layer 8 problem** |  | The OSI model has 7 layers. Layer 8 is the user. |
| **TL;DR** | Too Long; Didn't Read | Summary for the impatient. |
| **IMHO** | In My Humble Opinion | Usually followed by a not-so-humble opinion. |
| **AFAIK** | As Far As I Know | No guarantee. |
| **IIRC** | If I Remember Correctly | Probably wrong. |
| **YMMV** | Your Mileage May Vary | Your results may differ. |
| **FYI** | For Your Information | Just so you know. |
| **WIP** | Work In Progress | Not finished. Maybe never. |
| **ELI5** | Explain Like I'm Five | Please explain in simple terms. |
| **TIL** | Today I Learned | Share a new fact. |
| **FUD** | Fear, Uncertainty and Doubt | Spreading vague fear to influence decisions. |
| **n00b** |  | Newbie. Everybody starts as one. |
| **pwned** |  | Owned - totally defeated or hacked. Started as a typo. |
| **Script kiddie** |  | Unskilled attacker who uses other people's tools. |
| **Hacker** |  | Originally: someone who loves to explore and tinker with systems. |
| **BOFH** | Bastard Operator From Hell | Legendary fictional sysadmin who hates users. |
| **Grok** |  | To understand something deeply and intuitively. |
| **Kludge** |  | Clumsy but working solution. |
| **Cruft** |  | Old, useless code or data that piles up. |
| **Vaporware** |  | Announced product that never ships. |
| **Bloatware** |  | Software with too many unnecessary features or preinstalled junk. |
| **Dogfooding** |  | Using your own product internally. |
| **Bus factor** |  | How many team members can be hit by a bus before the project stalls. |
| **Easter egg** |  | Hidden feature or message in software. This screen saver has some. |
| **Konami code** |  | Up, up, down, down, left, right, left, right, B, A. Try it in the settings dialog. |
| **May the 4th** | May the Force be with you | May 4 is Star Wars Day - a pun every nerd has heard at least once a year. |
| **Blinkenlights** |  | Blinking status LEDs on computers. Looks important. |
| **There's no place like 127.0.0.1** |  | Home sweet localhost. |
| **10 types of people** |  | There are 10 types of people: those who understand binary and those who don't. |
| **Friday deploy** |  | Deploying to production on a Friday afternoon. Weekend plans optional. |
| **Turn it off and on again** |  | The universal IT fix. Works far more often than it should. |
| **Nerd sniping** |  | Distracting a nerd with an interesting problem. |
| **Sneakernet** |  | Moving data by carrying storage media around. Never underestimate it. |
| **Cargo cult programming** |  | Copying code rituals without understanding why they work. |
| **The cloud** |  | Just someone else's computer. |
| **Hacktoberfest** |  | Annual October event celebrating open-source contributions. |
| **Open source** |  | Software whose source code is public and may be studied, changed and shared. |
| **GPL** | GNU General Public License | Copyleft license: share it, change it, but keep it free. Like this screen saver. |

## AI & machine learning

| Term | Long form | Explanation |
|---|---|---|
| **AI** | Artificial Intelligence | Computers doing things that look intelligent. |
| **ML** | Machine Learning | Systems that learn patterns from data instead of being explicitly programmed. |
| **Deep learning** |  | Machine learning with multi-layered neural networks. |
| **Neural network** |  | Network of artificial neurons with weighted connections, loosely inspired by the brain. |
| **LLM** | Large Language Model | Neural network trained on huge amounts of text to understand and generate language. |
| **Transformer** |  | Neural network architecture based on attention - the T in GPT. |
| **GPT** | Generative Pre-trained Transformer | A family of large language models. |
| **Token** |  | Piece of text a language model processes - often part of a word. |
| **Prompt** |  | The input you give to an AI model. |
| **Context window** |  | How much text a model can consider at once. |
| **Hallucination** |  | An AI confidently states something that is not true. |
| **RAG** | Retrieval-Augmented Generation | The model looks up documents before answering. |
| **Fine-tuning** |  | Training a pre-trained model further on specific data. |
| **Embedding** |  | Vector of numbers representing meaning - similar things are close together. |
| **Inference** |  | Using a trained model to produce output. |
| **Overfitting** |  | The model memorizes the training data instead of learning to generalize. |
| **NLP** | Natural Language Processing | Computers working with human language. |
| **Computer vision** |  | Teaching computers to understand images and video. |
| **AGI** | Artificial General Intelligence | Hypothetical AI that can do any intellectual task a human can. |
| **Turing test** |  | Alan Turing's 1950 test: can a machine's answers be told apart from a human's? |
| **Chatbot** |  | Program that holds conversations in natural language. |
| **AI agent** |  | AI system that plans and executes multi-step tasks with tools. |

## Gaming

| Term | Long form | Explanation |
|---|---|---|
| **FPS** | First-Person Shooter | Game seen through the eyes of the player character. Not to be confused with frames per second - or maybe it is. |
| **RPG** | Role-Playing Game | You play a character, collect experience and make them stronger. Usually also loot. |
| **MMORPG** | Massively Multiplayer Online Role-Playing Game | An RPG shared with thousands of players in one persistent online world. |
| **RTS** | Real-Time Strategy | Build a base, gather resources, command armies - all at once and without pausing. |
| **MOBA** | Multiplayer Online Battle Arena | Two teams, three lanes, one base to destroy. And lots of arguing in the chat. |
| **NPC** | Non-Player Character | A character controlled by the game, not by a player. |
| **HP** | Hit Points | Your health. When it reaches zero: game over. |
| **XP** | Experience Points | Points that make your character level up. |
| **DLC** | Downloadable Content | Additional content for a game - sometimes worth it, sometimes cut from the main game. |
| **Loot box** |  | Virtual box with random rewards, often bought with real money. Gambling with extra steps. |
| **Speedrun** |  | Finishing a game as fast as possible. Records are measured in milliseconds. |
| **Any%** |  | Speedrun category: reach the end by any means, glitches allowed. |
| **Frame-perfect** |  | An input that must hit one exact frame - 1/60 of a second at 60 FPS. |
| **Lag** |  | Delay between your input and the reaction in the game. Always the reason you lost. |
| **Rage quit** |  | Leaving a game in anger. |
| **GG** | Good Game | Said at the end of a match. Sometimes even meant sincerely. |
| **Respawn** |  | Coming back to life after dying in a game. |
| **Save point** |  | A place where the game can be saved. Missing one costs hours. |
| **Permadeath** |  | When a character dies, it is gone for good. |
| **Roguelike** |  | Genre named after "Rogue" (1980): random levels, permadeath, one more try. |
| **Metroidvania** |  | Genre named after Metroid and Castlevania: one big map that opens up with new abilities. |
| **Open world** |  | A large game world the player can explore freely. |
| **Hitbox** |  | The invisible shape that decides whether something counts as a hit. |
| **Aimbot** |  | Cheat that aims automatically. Gets you banned. |
| **IDDQD** |  | The god mode cheat code from Doom (1993). IDKFA gives you all weapons and keys. |
| **Grinding** |  | Doing the same thing over and over to gain experience or items. |
| **Nerf** |  | A change that makes something weaker. The opposite is a buff. |
| **Tank** |  | Character who takes the damage so the rest of the team survives. Together with healer and DPS. |
| **DPS** | Damage Per Second | Damage output - and the role of the characters who deal it. |
| **Esports** |  | Competitive video gaming, often with professional teams and big prize money. |
| **Cutscene** |  | Non-interactive scene in a game that tells the story. |
| **QTE** | Quick Time Event | Press the shown button within a short time. Usually during the coolest scene. |
| **Game engine** |  | Software framework that handles graphics, physics and sound of a game. |
| **Pixel art** |  | Graphics deliberately built from visible pixels. |
| **Indie game** |  | Game made by a small independent team without a big publisher. |
| **Early access** |  | Paying to play a game that is not finished yet. |
| **Battle royale** |  | Many players drop onto a map, the last one standing wins. |
| **1-Up** |  | Extra life. Usually green and shaped like a mushroom. |
| **High score** |  | The best score ever reached - entered with three letters on arcade machines. |
| **Insert coin** |  | Arcade machines ran on coins. Your mom's change was the currency. |
| **The cake is a lie** |  | Famous line from Portal (2007) - and an internet meme ever since. |
| **It's dangerous to go alone!** |  | The old man in The Legend of Zelda (1986) hands you a sword. Take this! |
| **All your base are belong to us** |  | Mistranslated line from the Mega Drive version of Zero Wing (1991). An early internet meme. |
| **Do a barrel roll!** |  | Advice from Peppy Hare in Star Fox 64 (1997). Try typing it into a well-known search engine. |
| **Leeroy Jenkins** |  | Famous World of Warcraft video (2005): one player charges in, the carefully planned raid collapses. |

## Game consoles

| Term | Long form | Explanation |
|---|---|---|
| **Console generation** |  | Consoles are grouped in generations. Since the first Magnavox Odyssey (1972) there have been nine. |
| **PlayStation** |  | Sony's console family, starting 1994 in Japan. CD-ROMs brought 3D and full-motion video. |
| **PlayStation 2** |  | Sony's console from 2000 - the best-selling home console ever, with over 155 million units. |
| **PlayStation 5** |  | Sony's console from 2020 with a very fast SSD and the DualSense controller. |
| **Xbox** |  | Microsoft's console family since 2001. Basically a PC under the TV. |
| **Xbox 360** |  | Microsoft's console from 2005 - famous for the "Red Ring of Death". |
| **Red Ring of Death** | RROD | Three red lights on the Xbox 360: general hardware failure. Microsoft extended the warranty for it. |
| **Xbox Series X\|S** |  | Microsoft's console generation from 2020: the powerful X and the smaller, cheaper S. |
| **Nintendo 64** | N64 | Nintendo's console from 1996 with an analog stick and cartridges instead of CDs. |
| **GameCube** |  | Nintendo's console from 2001 with small 8 cm discs and a handle. |
| **Wii** |  | Nintendo's console from 2006 with motion controls. Wrist strap strongly recommended. |
| **Wii U** |  | Nintendo's console from 2012 with a tablet controller. Few people bought it. |
| **Nintendo Switch** |  | Nintendo's hybrid console from 2017 - plays on the TV or as a handheld. |
| **Nintendo Switch 2** |  | Successor of the Switch, released in 2025. |
| **Joy-Con** |  | The detachable controllers of the Nintendo Switch. Known for drifting sticks. |
| **Stick drift** |  | The analog stick moves although nobody touches it. Wear and tear. |
| **Game Boy** |  | Nintendo's handheld from 1989 with a green-tinted display. Came with Tetris. |
| **Nintendo DS** |  | Nintendo's handheld from 2004 with two screens, one of them a touchscreen. |
| **PS Vita** |  | Sony's handheld from 2011 with OLED screen and rear touch pad. |
| **Steam Deck** |  | Valve's handheld gaming PC from 2022, running Linux. |
| **Sega Saturn** |  | Sega's console from 1994 with two CPUs - hard to program. |
| **Dreamcast** |  | Sega's last console (1998) - with a built-in modem for online play. |
| **DualSense** |  | Controller of the PlayStation 5 with adaptive triggers and haptic feedback. |
| **Rumble** |  | Vibration in the controller when something happens in the game. |
| **Cartridge** |  | Game module with a ROM chip, plugged into the console. Fast loading, no scratches. |
| **Region lock** |  | A console only plays games from its own sales region. |
| **Backward compatibility** |  | A console can play games of its predecessor. |
| **Exclusive** |  | A game that is only available on one platform. |
| **Dev kit** |  | Special console hardware for game developers. |
| **Homebrew** |  | Unofficial software developed by hobbyists for consoles. |
| **Modchip** |  | Chip soldered into a console to bypass its restrictions. |
| **Cloud gaming** |  | The game runs in a data center, the video is streamed to you. Needs good latency. |

## Retro consoles

| Term | Long form | Explanation |
|---|---|---|
| **Magnavox Odyssey** |  | The first commercial home video game console (1972). Color overlays for the TV included. |
| **Pong** |  | Atari's table tennis arcade game from 1972 - the start of the video game industry. |
| **Atari 2600** |  | Atari's console from 1977 (as VCS) with joystick and cartridges. 128 bytes of RAM. |
| **Intellivision** |  | Mattel's console from 1979 with a number pad controller. |
| **ColecoVision** |  | Console from 1982 with arcade-quality graphics for its time. |
| **Vectrex** |  | Console from 1982 with its own built-in vector display. |
| **Famicom** | Family Computer | Nintendo's 8-bit console from 1983 in Japan. Red and white. |
| **NES** | Nintendo Entertainment System | Western version of the Famicom (1985 in the USA). Saved the video game market. |
| **10NES** |  | The NES lockout chip. Its fault when the power LED kept blinking. |
| **Blowing into cartridges** |  | Classic ritual to fix NES games that wouldn't start. Did not really help. |
| **Zapper** |  | The light gun of the NES (1985), used for Duck Hunt. The dog laughed at you. |
| **SNES** | Super Nintendo Entertainment System | Nintendo's 16-bit console (1990 in Japan as Super Famicom). |
| **Mode 7** |  | SNES graphics mode that rotates and scales a background layer - pseudo-3D for F-Zero and Mario Kart. |
| **Sega Master System** |  | Sega's 8-bit console from 1985. Very popular in Europe and Brazil. |
| **Mega Drive** | Genesis | Sega's 16-bit console (1988 in Japan, called Genesis in North America). |
| **Blast processing** |  | Sega's marketing buzzword for the speed of the Mega Drive. Nobody knew what it meant. |
| **Sega Mega-CD** |  | CD-ROM add-on for the Mega Drive (1991 in Japan), called Sega CD in North America. |
| **Sega 32X** |  | Add-on (1994) that turned the Mega Drive into a 32-bit console. A short-lived mushroom. |
| **Game Gear** |  | Sega's color handheld from 1990. Ate six AA batteries in a few hours. |
| **Atari Lynx** |  | The first handheld with a color display (1989). |
| **PC Engine** | TurboGrafx-16 | NEC's console from 1987 - very successful in Japan. |
| **Neo Geo** |  | SNK's console from 1990 with real arcade hardware. And arcade prices. |
| **3DO** | 3DO Interactive Multiplayer | CD console from 1993 - launched at 699 US dollars. |
| **Atari Jaguar** |  | Atari's last console (1993), advertised as 64-bit: "Do the math." |
| **Virtual Boy** |  | Nintendo's 3D console from 1995 with red monochrome display. Headaches included. |
| **Game Boy Color** |  | Nintendo's handheld from 1998 - finally in color. |
| **Sprite flicker** |  | Too many sprites on one line (NES limit: 8) - the console makes them flicker in turns. |
| **Game Genie** |  | Cheat cartridge from 1990 that changes game values with codes. |
| **Video game crash of 1983** |  | Collapse of the North American video game market after a flood of bad games. |
| **E.T. (Atari)** |  | Atari 2600 game from 1982, developed in about five weeks. Unsold cartridges were buried in a landfill. |
| **Emulator** |  | Software that imitates the hardware of another system so its programs can run. |
| **ROM dump** |  | A copy of the contents of a game cartridge, used by emulators. |

## Retro computers

| Term | Long form | Explanation |
|---|---|---|
| **ENIAC** | Electronic Numerical Integrator and Computer | One of the first electronic general-purpose computers (1945): 18,000 vacuum tubes. |
| **Zuse Z3** |  | Konrad Zuse's Z3 (1941) - the first working programmable, fully automatic digital computer. |
| **PDP-11** |  | Popular DEC minicomputer from 1970. Unix grew up on it. |
| **Xerox Alto** |  | Computer from 1973 with a graphical user interface and a mouse - years ahead of its time. |
| **Altair 8800** |  | Kit computer from 1975 - its BASIC became the first product of Microsoft. |
| **Cray-1** |  | Supercomputer from 1976 with a famous C-shaped design and a bench around it. |
| **Apple II** |  | Apple's home computer from 1977 with color graphics. VisiCalc made it a business tool. |
| **TRS-80** |  | Tandy/Radio Shack computer from 1977, nicknamed "Trash-80". |
| **IBM PC 5150** |  | The original IBM PC from 1981 - ancestor of all x86 PCs. |
| **ZX81** |  | Sinclair's computer from 1981 with 1 KB of RAM and a membrane keyboard. |
| **ZX Spectrum** |  | Sinclair's home computer from 1982 with rubber keys. A legend in the UK. |
| **BBC Micro** |  | Acorn's computer from 1981 for the BBC Computer Literacy Project. Found in many British schools. |
| **Acorn Archimedes** |  | Computer from 1987 - the first one with an ARM processor. |
| **Amstrad CPC** |  | Home computer from 1984 with built-in tape or disk drive. Sold as Schneider CPC in Germany. |
| **MSX** |  | Home computer standard from 1983, very popular in Japan and the Netherlands. |
| **Atari ST** |  | Atari's 16-bit computer from 1985 with built-in MIDI ports - a favorite of musicians. |
| **Macintosh 128K** |  | Apple's first Mac from 1984 - brought the mouse and the GUI to the masses. |
| **KC 85** |  | Home computer series from East Germany (from 1984), made in Mühlhausen. |
| **NeXT** |  | NeXT Computer (1988) - Tim Berners-Lee wrote the first web browser and server on one. |
| **CP/M** | Control Program for Microcomputers | Operating system from 1974, the role model for MS-DOS. |
| **MS-DOS** |  | Microsoft's disk operating system from 1981. C:\&gt; was home. |
| **AUTOEXEC.BAT** |  | DOS startup file. Together with CONFIG.SYS tuned for every last KB of free memory. |
| **640 KB** |  | Conventional memory limit of DOS. The famous "enough for anybody" quote was never proven. |
| **BASIC** | Beginner's All-purpose Symbolic Instruction Code | Programming language from 1964 - built into almost every home computer. |
| **10 PRINT "HELLO"** |  | 20 GOTO 10 - the first program written on countless demo computers in department stores. |
| **GOTO** |  | Jump statement. Dijkstra's letter "Go To Statement Considered Harmful" (1968) is a classic. |
| **MOS 6502** |  | Cheap 8-bit CPU from 1975 - inside the Apple II, the C64 (as 6510), the NES and the Atari 2600. |
| **Zilog Z80** |  | 8-bit CPU from 1976 - inside the ZX Spectrum, the CPC, MSX computers and many more. |
| **Intel 8086** |  | 16-bit CPU from 1978 - the origin of the x86 architecture. |
| **Motorola 68000** |  | 16/32-bit CPU from 1979 - inside the Amiga, the Atari ST, the first Mac and the Mega Drive. |
| **CGA** | Color Graphics Adapter | IBM graphics card from 1981: 320x200 with 4 colors. Cyan and magenta forever. |
| **EGA** | Enhanced Graphics Adapter | IBM graphics card from 1984 with 16 colors. |
| **Hercules** |  | Monochrome graphics card from 1982 with 720x348 pixels. Sharp text, amber or green. |
| **AdLib** |  | Sound card from 1987 with FM synthesis. |
| **Sound Blaster** |  | Creative's sound card from 1989. SET BLASTER=A220 I5 D1 - everybody knew it by heart. |
| **PC speaker** |  | Built-in beeper of the PC. Some games squeezed speech out of it. |
| **Dial-up modem** |  | Connected computers over the phone line. The handshake noise is unforgettable. |
| **BBS** | Bulletin Board System | Dial-in mailbox before the web: messages, files and door games. |
| **Hayes command set** |  | AT commands for modems: ATDT dials a number, ATH0 hangs up. |
| **Tape loading** |  | Loading programs from audio cassettes. Took minutes and sounded like a fax. |
| **Flippy disk** |  | A 5.25" floppy with a second notch punched in so both sides could be used. |

## Commodore & Amiga

| Term | Long form | Explanation |
|---|---|---|
| **Commodore PET** |  | Commodore's first computer (1977) with built-in monitor and tape drive. |
| **VIC-20** |  | Commodore's home computer from 1980 - the first computer to sell one million units. |
| **C64** | Commodore 64 | Home computer from 1982 - the best-selling single computer model, an estimated 12.5 to 17 million units. |
| **C128** | Commodore 128 | Successor of the C64 (1985) with three modes: C128, C64 and CP/M. |
| **C16** | Commodore 16 | Inexpensive home computer from 1984 - not compatible with the C64. |
| **Plus/4** |  | Commodore's home computer from 1984 with built-in office software. |
| **SID** | Sound Interface Device | The C64 sound chip (MOS 6581) by Bob Yannes. Chiptune music is still made for it. |
| **VIC-II** |  | The graphics chip of the C64: 16 colors, 8 hardware sprites. |
| **READY.** |  | The prompt of the C64 BASIC. A blinking cursor below it. |
| **38911 BASIC BYTES FREE** |  | The start screen message of the C64. 64 KB of RAM, but only that much for BASIC. |
| **LOAD"\*",8,1** |  | Loads the first program from disk drive 8 into its original memory address. |
| **POKE 53280,0** |  | Sets the C64 border color to black. Every C64 kid knows it. |
| **SYS 64738** |  | Jumps to the reset routine of the C64. |
| **1541** |  | The C64 floppy drive - slow, with its own 6502 CPU inside. |
| **Fast loader** |  | Software or cartridge that makes the 1541 load several times faster. |
| **Datasette** |  | Commodore's cassette drive for programs on audio tape. |
| **Action Replay** |  | Famous cheat and freeze cartridge for C64 and Amiga. |
| **Jack Tramiel** |  | Founder of Commodore: "Computers for the masses, not the classes." Later he bought Atari's computer division. |
| **Amiga 1000** |  | The first Amiga (1985) - multitasking and 4096 colors when PCs showed text. |
| **Amiga 500** |  | The best-selling Amiga (1987) - the gaming machine of a generation. |
| **Amiga 1200** |  | Amiga from 1992 with the AGA chipset and a 68020 CPU. |
| **Amiga 4000** |  | High-end Amiga from 1992 - used for video and 3D graphics. |
| **CDTV** | Commodore Dynamic Total Vision | Amiga-based multimedia CD player from 1991. |
| **CD32** | Amiga CD32 | Commodore's game console from 1993, based on the Amiga 1200. |
| **Jay Miner** |  | "Father of the Amiga" - he designed its custom chips (and before that the Atari 2600 graphics chip). |
| **Agnus, Denise, Paula** |  | The Amiga custom chips: Agnus for DMA, blitter and copper, Denise for graphics, Paula for sound and disk. |
| **Blitter** |  | Amiga coprocessor that copies and combines memory blocks very quickly. |
| **Copper** |  | Amiga coprocessor synchronized with the video beam - for colorful raster effects. |
| **OCS** | Original Chip Set | The chipset of the first Amigas. ECS (Enhanced Chip Set) followed. |
| **AGA** | Advanced Graphics Architecture | Amiga chipset from 1992: 256 colors from a palette of 16.7 million. |
| **HAM** | Hold-And-Modify | Amiga graphics mode that shows 4096 colors at once by modifying the previous pixel. |
| **Kickstart** |  | The Amiga ROM with the core of the operating system. |
| **Workbench** |  | The graphical desktop of AmigaOS. |
| **AmigaOS** |  | Operating system of the Amiga - preemptive multitasking in 1985. |
| **Boing Ball** |  | The red and white checkered ball of the first Amiga demo (1984) - the Amiga mascot. |
| **880 KB** |  | Capacity of an Amiga double-density floppy - more than the 720 KB of a PC. |
| **Drive click** |  | The Amiga floppy drive clicks every few seconds when it is empty. Calming. Or not. |
| **ADF** | Amiga Disk File | Image file of an Amiga floppy disk, used by emulators. |
| **MOD** |  | Music module format from the Amiga with 4 channels and samples. Created by Soundtracker (1987). |
| **Tracker** |  | Music program that plays notes in vertical patterns - Soundtracker, ProTracker, OctaMED. |
| **Demoscene** |  | Artists and coders making real-time audiovisual demos. Revision in Saarbrücken is its biggest party. |
| **Cracktro** |  | Intro of a cracking group in front of a copied game - often a small masterpiece. |
| **Deluxe Paint** |  | Painting program by Electronic Arts (1985), the standard for Amiga graphics. |
| **Video Toaster** |  | NewTek's video production system for the Amiga (1990) - with LightWave 3D. |
| **Lemmings** |  | Puzzle game from 1991 - originally developed for the Amiga. Oh no! |
| **Turrican** |  | Action game series by Manfred Trenz, starting 1990 on the C64. |
| **The Great Giana Sisters** |  | German jump-and-run from 1987 - withdrawn because it was too similar to a famous plumber. |
| **UAE** |  | Amiga emulator (WinUAE on Windows). Needs a Kickstart ROM. |
| **VICE** | Versatile Commodore Emulator | Emulates the C64 and other Commodore 8-bit computers. |
| **Commodore bankruptcy** |  | Commodore International filed for bankruptcy in 1994. The German company Escom bought the brand in 1995. |
