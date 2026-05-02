/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chris won <cwon@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by cwon              #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sasakuya <sasakuya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by sasakuya          #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by sasakuya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"
#include <cstdlib>

int main(int argc, char **argv) {

    if (argc != 3) {
        std::cerr << "Usage: ./ircserv <port> <password>\n";
        return 1;
    }

    int port = std::atoi(argv[1]);
    
    if (port < 1024 || port > 65535) {
        std::cerr << "Error: Port must be between 1024 and 65535\n";
        return 1;
    }

    try {
        signal(SIGINT, Server::handleSignal);
        signal(SIGQUIT, Server::handleSignal);
        Server irc(port, argv[2]);
        irc.run();
    } catch (const std::exception &e) {
        std::cerr << "Server Error: " << e.what() << '\n';
        return 1;
    }

    return 0;

}
