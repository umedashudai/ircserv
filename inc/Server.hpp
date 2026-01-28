/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 13:47:29 by shuu              #+#    #+#             */
/*   Updated: 2026/01/28 15:11:03 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef  SERVER_HPP
# define SERVER_HPP

#include <iostream>
#include <vector>
#include <sstream>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <fcntl.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <poll.h>
#include <csignal>
#include <cstring>
#include <cstdlib>
#include <fstream>
#include <ctime>
#include <string>
#include "Client.hpp"
#include "Channel.hpp"
#include "replies.hpp"

class Client;
class Channel;

class Server {
    private:
        int Port;
	    int SerSocketFd;
	    static bool Signal;
        std::string Password;
	    std::vector<Client> clients;
		std::vector<Channel> channels;
	    std::vector<struct pollfd> fds;
    public:
        Server(){SerSocketFd = -1;};
        void ServerInit(int port, std::string pass);
	    void SerSocket();
	    void AcceptNewClient();
	    void ReceiveNewData(int fd);
	    static void SignalHandler(int signum);
		Client *GetClient(int fd);
		Channel *GetChannel(std::string name);
	    void CloseFds();
	    void ClearClients(int fd);
		void _sendResponse(std::string res, int fd);
		void senderror(int code, std::string clientname, int fd, std::string msg);
		void senderror(int code, std::string clientname, std::string channelname, int fd, std::string msg);
		std::vector<std::string> cmd_split(std::string& str);
		void client_auth(int fd, std::string cmd);
		void set_user(int fd, std::string cmd);
		void set_nick(int fd, std::string cmd);
		bool is_special(char c);
		bool is_vaildNick(std::string& nickname);
		bool nickNameInUse(std::string& nickname);
		bool SplitJoin(std::vector<std::pair<std::string, std::string>> &token, std::string cmd, int fd);
		void JOIN(int fd, std::string cmd);
		void PRIVMSG(int fd, std::string cmd);
		void NotExistCh(std::vector<std::pair<std::string, std::string> >&token, int i, int fd);
		void ExistCh(std::vector<std::pair<std::string, std::string>> &token, int i, int j, int fd);
		int SearchForClients(std::string nickname);
		void FindPM(std::string cmd, std::string tofind, std::string &str);
		std::string SplitCmdPM(std::string &cmd, std::vector<std::string> &tmp);
		std::string SplitCmdPrivmsg(std::string cmd, std::vector<std::string> &tmp);
		void	CheckForChannels_Clients(std::vector<std::string> &tmp, int fd);
		void KICK(int fd, std::string cmd);
		std::string SplitCmdKick(std::string cmd, std::vector<std::string> &tmp, std::string &user, int fd);
		bool noregistered(int fd);
		void INVITE(int &fd, std::string &cmd);
};

#endif
