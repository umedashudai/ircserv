/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:13:57 by shuu              #+#    #+#             */
/*   Updated: 2026/01/24 16:58:10 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

int isPortValid(std::string port) {
    return port.find_first_not_of("0123456789") == std::string::npos && \
    std::atoi(port.c_str()) >= 1024 && std::atoi(port.c_str()) <= 65535;
}

int main(int ac, char **av) {
    Server ser;
    
    if (ac != 3) {
        std::cerr << "Usage:./ircserv <port> <password>" << std::endl;
        return 1;
    }
    std::cout << "---- SERVER ----" << std::endl;
    try {
        signal(SIGINT, Server::SignalHandler);
        signal(SIGQUIT, Server::SignalHandler);
        if (!isPortValid(av[1]) || !*av[2]|| std::strlen(av[2]) < 8)
            throw std::runtime_error("Port or Password is invalid");
        ser.ServerInit(std::atoi(av[1]), av[2]);
    } catch(const std::exception& e) {
        ser.CloseFds();
        std::cerr << e.what() << std::endl;
    }
    std::cout << "The Server Closed!" << std::endl;
    return 0;
}

// 今やること
// PASS・NICK・USERコマンドのparserとコマンドによる情報登録
// 次やること
// チャンネル空間作成し複数clinetがテキスト通信できるようにする
