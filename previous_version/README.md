*This project has been created as part of the 42 curriculum by cwon, sasakuya.*

# Description

IRC has been among the most monumental old-school relic in Internet telecommunication history circa late of 1990s when low-speed modem was still the only primary device to establish the connection, along with the presence of two(2) legendary software applications of that time: MIRC and Mirabilis-ICQ. The main features of IRC-Chat rely on distributive IRC client applications such as MIRC for Windows and IRSSI for linux-based environment; whereas IRC Server is fundamental to have as a centralized pool-hub that serves, relays, and manages traffic of messages-exchange via direct-socket transmission/s, instead of utilizing database as transitional holder.

This IRCSERV project attempts to resurrect a mini-replica of that classic internet historic IRC Server, as well as to research and dissect deeply into the behavioral process over how each message gets transmitted and delivered from sender to receiver within the IRC realm.

## Technical Features

Per instructions stated: this mini-replica IRCSERV solely focuses to build the IRC Server Behavioral Prototype and not the client application. Whereas the adequately-rich technical features attempted ranges from commands facilitating the chat operations up to intermediate service categories, ranging from:

a. The creation of new chatroom, with the original chatroom creator/pioneer would automatically inherit the first OP/Power-Admin's Crown Badge (@) to exercise Managerial Authority over the chatroom.

b. Capability to change Nickname.

c. Public Messaging.

d. Sending Private Message directly to targetted user/s within the same chatroom or even across different chat rooms.

e. Managing Chatroom via MODE Administration.

f. Listing all Population names inside the chatroom

g. Setting public topic in the chatroom.

h. Chatroom invite.

i. Chatroom password-arming.

j. OP/Power-Admin promotion and downgrading.

k. Chatroom population limiting and liberating.

l. Kicking an unwanted user out of the chatroom arena - with or without any message, explaining the reason why.  

m. Robust IRC Chat Server that stays ALIVE.

n. Single Pool-Hub and direct Socket Transmission Delivery.

o. Soft-Handling of User/s who Quit the Chatroom.

p. Soft-Handling of Server Shutdown.

q. Passing All Valgrind Memory Leak Flags.

# Instructions

How to start IRCSERV

Step 01. Initiate the IRCSERV at the standard port 6667, by typing:

    ./ircserv 6667 <your_password_here>

Step 02. User may opt types of IRC-Chat clients to access and test the IRCSERV service feature using:

    nc (netcat) for the most basic chat application:

        nc -C 127.0.0.1 6667

    irssi (linux-based) for a convenient way to chat (RECOMMENDED):

        irssi -c 127.0.0.1 -p 6667 -w <your_password_here>

## Using Netcat (nc)

User/s who opt to use Netcat (nc) could then proceed with manual typing:

    PASS <your_password_here>
        to set your password

    NICK <your_nickname_here>
        to set your nickname

    USER <your_user_here> 0 * :<your_name> or <your_note> (type anything here)
        to set your user profile

        0 is the Preset Default Value
        * is Unused Hostname Placeholder
        : Anything behind this mark will be regarded as a whole sentence, regardless of any spaces

    JOIN #<any_chatroom_channel_name>
        to join a chatroom/channel

    TOPIC #<any_chatroom_channel_name> <set_your_topic_here>
        to set a public topic within a chatroom

    PRIVMSG <targetted_user_nickname> <your_message>
        to send private message to a specific user_nickname
        (Targetted User Nickname is Case-Sensitive)

    MODE #<any_chatroom_channel_name> +i
        to make the Chatroom into By-Invitation Only [This is under OP/Power-Admin's Authority]

    MODE #<any_chatroom_channel_name> -i
        to make the Chatroom into Free Open Chatroom

    MODE #<any_chatroom_channel_name> +o <target_user_nickname>
        to promote someone into Chatroom OP/Power-Admin to gain (@) Crown Badge

    MODE #<any_chatroom_channel_name> -o <target_user_nickname>
        to degrade any OP/Power-Admin into Normal User

    MODE #<any_chatroom_channel_name> +k <your_chatroom_password>
        to arm the Chatroom Access with Password

    MODE #<any_chatroom_channel_name> -k
        to disarm the Chatroom Without Password

    MODE #<any_chatroom_channel_name> +l <number_of_members_allowed>
        to set maximum limit of how many people can be in the chatroom

    MODE #<any_chatroom_channel_name> -l
        to liberate the chatroom from maximum member limit

    MODE #<any_chatroom_channel_name> +t
        to make only OP/Power-Admin who can set the Chatroom Public Topic

    MODE #<any_chatroom_channel_name> -t
        to liberate anyone can set the Chatroom Public Topic

    INVITE <any_user_nickname> #<any_chatroom_channel_name>
        to invite someone into Invite-Only Chatroom

    KICK <any_user_nickname>
        to Kick Out someone out of the chatroom

    KICK <any_user_nickname> <your_message here>
        to Kick Out someone out of the chatroom, along with a message explaining the reason why

    PING 127.0.0.1 6667
        to send Ping-Signal to IRCSERV Server

    QUIT
        to quit chat session

    CTRL-C
        to exit Netcat

## Using IRSSI

User/s who opt to use IRSSI could then proceed with manual typing (CASE-INSENSITIVE):

    /NICK <choose_your_nickname>
        to choose and set a nickname

    /CHANNEL #<chatroom_channel_name> -or- /JOIN #<chatroom_channel_name>
        to join a certain chatroom/channel

        If a channel name doesn't exist, it would be created and the first person creating it would automatically earn OP/Power-Admin Authority with (@) Crown Badge
        Once inside, a user can type anything in the chatroom to send any message publicly, readable by all inside that same chatroom

    /NAMES
        to list all population nicknames inside the channel with statistic of how many user, how many OPs, etc.

    /QUOTE PRIVMSG <any_user_nickname> <your_message_here>
        to send a direct private message to a specific user - within the same room or across another chatroom 

    /MSG <any_user_nickname> <your_message_here>
        this command behaves similarly to /QUOT PRIVMSG above

    /PING 127.0.0.1 6667
        to send Ping-Signal to IRCSERV Server

    /TOPIC #<any_chatroom_channel_name> <set_your_topic_here>
        to set Public Topic within the chatroom

    /MODE #<any_chatroom_channel_name> +i
        to make the Chatroom into By-Invitation Only
        Only OP/Power-Admin's Authority with (@) Crown Badge can do this

    /MODE #<any_chatroom_channel_name> -i
        to make the Chatroom back into Free Open Chatroom

    /MODE #<any_chatroom_channel_name> +o <target_user_nickname>
        to promote someone into Chatroom OP/Power-Admin to gain (@) Crown Badge

    /MODE #<any_chatroom_channel_name> -o <target_user_nickname>
        to degrade any OP/Power-Admin into Normal User

    /MODE #<any_chatroom_channel_name> +k <your_chatroom_password>
        to arm the Chatroom Access with Password

    /MODE #<any_chatroom_channel_name> -k
        to disarm the Chatroom Without Password

    /MODE #<any_chatroom_channel_name> +l <number_of_members_allowed>
        to set maximum limit of how many people can be in the chatroom

    /MODE #<any_chatroom_channel_name> -l
        to liberate the chatroom WITHOUT any maximum member limit

    /MODE #<any_chatroom_channel_name> +t
        to make only OP/Power-Admin who can set the Chatroom Public Topic

    /MODE #<any_chatroom_channel_name> -t
        to liberate anyone can set the Chatroom Public Topic

    /INVITE <any_user_nickname> #<any_chatroom_channel_name>
        to invite someone into Invite-Only Chatroom

    /KICK <any_user_nickname>
        to Kick Out someone out of the chatroom

    /KICK <any_user_nickname> <your_message here>
        to Kick Out someone out of the chatroom + with a message explaining the reason why

    /QUIT
        to quit chat session

    CTRL-C
        to exit IRSSI or to shutdown IRCSERV Server

# Resources

## The Use of Artificial Intelligence (A.I)

This project took more than 30-days in its research and trial-error catch. The use of Artificial Intelligence (A.I) during this project was allocated to relieve mundane repetitive various testing tasks during debugging for trial and error;  as well as to lead efficiency in finding bug and errors during the critical code-balancing during the complex looping-phase of integrating the sensitive bloc governing MODES and the five(5)-flags.

## Bibliography

[1] J. Oikarinen and D. Reed, "Internet Relay Chat Protocol," RFC 1459, May 1993. [Online]. Available: [https://datatracker.ietf.org/doc/html/rfc1459](https://datatracker.ietf.org/doc/html/rfc1459)  

[2] C. Kalt, "Internet Relay Chat: Architecture," RFC 2810, Apr. 2000. [Online]. Available: [https://datatracker.ietf.org/doc/html/rfc2810](https://datatracker.ietf.org/doc/html/rfc2810)  

[3] C. Kalt, "Internet Relay Chat: Channel Management," RFC 2811, Apr. 2000. [Online]. Available: [https://datatracker.ietf.org/doc/html/rfc2811](https://datatracker.ietf.org/doc/html/rfc2811)  

[4] C. Kalt, "Internet Relay Chat: Client Protocol," RFC 2812, Apr. 2000. [Online]. Available: [https://datatracker.ietf.org/doc/html/rfc2812](https://datatracker.ietf.org/doc/html/rfc2812)  

[5] IRCv3 Working Group, "IRCv3 Specifications," 2026. [Online]. Available: [https://ircv3.net/specs/](https://ircv3.net/specs/)  

[6] B. Hall, "Beej's Guide to Network Programming," Version 3.1.5, 2023. [Online]. Available: [https://beej.us/guide/bgnet/](https://beej.us/guide/bgnet/)  

[7] W. R. Stevens, B. Fenner, and A. M. Rudoff, *UNIX Network Programming, Volume 1: The Sockets Networking API*, 3rd ed. Upper Saddle River, NJ, USA: Addison-Wesley, 2004.  

[8] IEEE and The Open Group, "The Open Group Base Specifications Issue 7: poll," 2018. [Online]. Available: [https://pubs.opengroup.org/onlinepubs/9699919799/functions/poll.html](https://pubs.opengroup.org/onlinepubs/9699919799/functions/
poll.html)  

[9] Linux Manual Pages, "socket(2) - Linux manual page," [Online]. Available: [https://man7.org/linux/man-pages/man2/socket.2.html](https://man7.org/linux/man-pages/man2/socket.2.html)  

[10] Linux Manual Pages, "fcntl(2) - Linux manual page," [Online]. Available: [https://man7.org/linux/man-pages/man2/fcntl.2.html](https://man7.org/linux/man-pages/man2/fcntl.2.html)  

[11] B. Stroustrup, *The C++ Programming Language*, Special ed. Reading, MA, USA: Addison-Wesley, 2000.  

[12] S. Meyers, *Effective C++: 55 Specific Ways to Improve Your Programs and Designs*, 3rd ed. Upper Saddle River, NJ, USA: Addison-Wesley, 2005.  

[13] ISO/IEC, "Programming Languages — C++," ISO/IEC 14882:1998, 1998.  

[14] R. C. Martin, *Clean Code: A Handbook of Agile Software Craftsmanship*. Upper Saddle River, NJ, USA: Prentice Hall, 2008.  

[15] Cppreference, "Standard library header," 2026. [Online]. Available: [https://en.cppreference.com/w/cpp/header/map](https://en.cppreference.com/w/cpp/header/map)  

[16] Irssi Project, "Irssi Documentation and Command Reference," 2025. [Online]. Available: [https://irssi.org/documentation/](https://irssi.org/documentation/)  

[17] Valgrind Developers, "Valgrind User Manual," 2026. [Online]. Available: [https://valgrind.org/docs/manual/manual.html](https://valgrind.org/docs/manual/manual.html)  

[18] GNU Project, "GNU Make Manual," Free Software Foundation, 2023. [Online]. Available: [https://www.gnu.org/software/make/manual/](https://www.gnu.org/software/make/manual/)  

[19] Netcat Developers, "Network Arbitrary Data Transmit and Receive (nc)," [Online]. Available: [https://linux.die.net/man/1/nc](https://linux.die.net/man/1/nc)  

[20] 42 Network, "ft_irc Project Subject PDF," 42 School Curriculum, 2026.  

[21] K. Fall and W. R. Stevens, *TCP/IP Illustrated, Volume 1: The Protocols*, 2nd ed. Upper Saddle River, NJ, USA: Addison-Wesley, 2011.  

[22] IBM Documentation, "Socket Programming Guide and Tutorial," IBM Power Systems, 2024. [Online]. Available: [https://www.ibm.com/docs/en/i/7.4?topic=programming-sockets](https://www.ibm.com/docs/en/i/7.4?topic=programming-sockets)  

[23] Oracle Corporation, "Chapter 10: Programming with Sockets," *Networking Interfaces Guide*, 2021.  

[24] ASCII World, "ASCII Table and Character Code Reference," 2026. [Online]. Available: [http://www.asciitable.com/](http://www.asciitable.com/)  

[25] D. J. Bernstein, "A tutorial on socket programming," 2022. [Online]. Available: [https://cr.yp.to/docs/unixport/sockets.html](https://cr.yp.to/docs/unixport/sockets.html)  
