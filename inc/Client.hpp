/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 16:27:12 by shuu              #+#    #+#             */
/*   Updated: 2026/01/26 15:58:44 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP
# define CLIENT_HPP

#include <iostream>
#include <vector>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <poll.h>
#include <csignal>

class Client {
    private:
        int Fd;
        std::string IPadd;
        bool registered;
        bool logined;
        std::string nickname;
        std::string username;
        bool isOperator;
	    std::string buffer;
	    std::vector<std::string> ChannelsInvite;
    public:
        Client(void);
        int GetFd(void);
        void SetFd(int fd);
        void setIpAdd(std::string ipadd);
        std::string getIpAdd(void);
        bool getRegistered(void);
        void setRegistered(bool Registered);
        bool getLogedIn(void);
        void setLogedIn(bool LogedIn);
        std::string GetNick(void);
        void SetNick(std::string nick);
        std::string GetUser(void);
        void SetUser(std::string user);
        bool GetInvitedChannel(std::string &ChName);
        std::string getBuffer(void);
        std::string getHostname(void);
        void setBuffer(std::string recived);
        void clearBuffer(void);
        void AddChannelInvited(std::string &chname);
        void RmChannelInvited(std::string &chname);
};  

#endif
