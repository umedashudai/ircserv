/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 13:47:54 by shuu              #+#    #+#             */
/*   Updated: 2026/01/28 15:14:39 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Server.hpp"

void Server::ClearClients(int fd) {
    for (size_t i = 0; i < this->fds.size(); i++) {
        if (this->fds[i].fd == fd) {
            this->fds.erase(this->fds.begin() + i);
            break;
        }
    }
}

bool Server::Signal = false;

void Server::SignalHandler(int sig) {
    (void)sig;
    std::cout << "Signal Received!" << std::endl;
    Server::Signal = true;
}

void Server::CloseFds(void) {
    for (size_t i = 0; i < this->clients.size(); i++) {
        std::cout << "Client <" << this->clients[i].GetFd() << "> Disconnect" << std::endl;
        close(this->clients[i].GetFd());
    }
    if (this->SerSocketFd != -1) {
        std::cout << "Server <" << this->SerSocketFd << "> Disconnect" << std::endl;
        close(this->SerSocketFd);
    }
}

Client *Server::GetClient(int fd) {
    for (size_t i = 0; i < this->clients.size(); i++) {
        if (this->clients[i].GetFd() == fd)
            return &this->clients[i];
    }
    return NULL;
}

Channel *Server::GetChannel(std::string name) {
	for (size_t i = 0; i < this->channels.size(); i++){
		if (this->channels[i].GetName() == name)
			return &channels[i];
	}
	return NULL;
}

void Server::_sendResponse(std::string res, int fd) {
    if (send(fd, res.c_str(), res.size(), 0) == -1)
        std::cerr << "Response send() faild" << std::endl;
}

void Server::senderror(int code, std::string clientname, int fd, std::string msg)
{
	std::stringstream ss;
	ss << ":localhost " << code << " " << clientname << msg;
	std::string resp = ss.str();
	if(send(fd, resp.c_str(), resp.size(),0) == -1)
		std::cerr << "send() faild" << std::endl;
}

void Server::senderror(int code, std::string clientname, std::string channelname, int fd, std::string msg)
{
	std::stringstream ss;
	ss << ":localhost " << code << " " << clientname << " " << channelname << msg;
	std::string resp = ss.str();
	if(send(fd, resp.c_str(), resp.size(),0) == -1)
		std::cerr << "send() faild" << std::endl;
}

std::vector<std::string> Server::cmd_split(std::string& str) {
    std::vector<std::string> vec;
    std::istringstream stm(str);
    std::string token;

    while (stm >> token) {
        vec.push_back(token);
        token.clear();
    }
    return vec;
}

bool Server::noregistered(int fd) {
    Client *cli = this->GetClient(fd);
    if (!cli->getRegistered() || !cli->getLogedIn() || cli->GetUser().empty() || cli->GetNick().empty())
        return false;
    return true;
}

void Server::ReceiveNewData(int fd) {
    std::vector<std::string>split_cmd;
    std::string cmd;
    char buff[1024];
    ssize_t bytes;
    
    memset(buff, 0, sizeof(buff));
    bytes = recv(fd, buff, sizeof(buff) - 1, 0);
    if (bytes <= 0) {
        std::cout << "Client <" << fd << "> Disconnected" << std::endl;
        ClearClients(fd);
        close(fd);
    } else {
        buff[bytes] = '\0';
        cmd = buff;
        std::cout << "Client <" << fd << "> Data: " << buff;
        size_t found = cmd.find_first_not_of(" \t\v");
        if (found == std::string::npos)
            return;
        //ここでコマンドparseする
        split_cmd = cmd_split(cmd);
        std::cout << "split_cmd[0]=" << split_cmd[0] << std::endl;
        if (split_cmd.size() && (split_cmd[0] == "PASS" || split_cmd[0] == "pass"))
            this->client_auth(fd, cmd);
        else if (split_cmd.size() && (split_cmd[0] == "NICK" || split_cmd[0] == "nick"))
            this->set_nick(fd, cmd);
        else if (split_cmd.size() && (split_cmd[0] == "USER" || split_cmd[0] == "user"))
            this->set_user(fd, cmd);
        else if (this->noregistered(fd)) {
            if (split_cmd.size() && (split_cmd[0] == "JOIN" || split_cmd[0] == "join"))
                this->JOIN(fd, cmd);
            else if (split_cmd.size() && (split_cmd[0] == "PRIVMSG" || split_cmd[0] == "privmsg"))
                this->PRIVMSG(fd, cmd);
            else if (split_cmd.size() && (split_cmd[0] == "INVITE" || split_cmd[0] == "invite"))
                this->INVITE(fd, cmd);
            else if (split_cmd.size() && (split_cmd[0] == "KICK" || split_cmd[0] == "kick"))
                this->KICK(fd, cmd);
            else if (split_cmd.size() && (split_cmd[0] == "MODE" || split_cmd[0] == "mode"))
                this->KICK(fd, cmd);
            else if (split_cmd.size() && (split_cmd[0] == "TOPIC" || split_cmd[0] == "mode"))
                this->KICK(fd, cmd);
        }
        else if (!this->noregistered(fd))
            _sendResponse(ERR_NOTREGISTERED(std::string("*")), fd);

    }
}

void Server::AcceptNewClient(void) {
    Client cli;
    struct sockaddr_in cliadd;
    struct pollfd NewPoll;
    socklen_t len;
    int incofd;

    len = sizeof(cliadd);
    incofd = accept(this->SerSocketFd, (sockaddr *)&(cliadd), &len);
    if (incofd == -1) {
        std::cout << "accept() failed" << std::endl;
        return;
    }
    if (fcntl(incofd, F_SETFL, O_NONBLOCK) == -1) {
        std::cout << "fcntl() failed" << std::endl;
        return;
    }
    NewPoll.fd = incofd;
    NewPoll.events = POLLIN;
    NewPoll.revents = 0;
    cli.SetFd(incofd);
    cli.setIpAdd(inet_ntoa(cliadd.sin_addr));
    this->clients.push_back(cli);
    this->fds.push_back(NewPoll);
    std::cout << "Client <" << incofd << "> Connected" << std::endl;
}

void Server::SerSocket(void) {
    
    struct sockaddr_in add;
    struct pollfd NewPoll;
    int en;
    
    add.sin_family = AF_INET;
    add.sin_addr.s_addr = INADDR_ANY;
    add.sin_port = htons(this->Port);
    this->SerSocketFd = socket(AF_INET, SOCK_STREAM, 0);
    if (this->SerSocketFd == -1)
        throw std::runtime_error("faild to create socket");
    en = 1;
    if (setsockopt(this->SerSocketFd, SOL_SOCKET, SO_REUSEADDR, &en, sizeof(en)) == -1)
        throw std::runtime_error("faild to set option (SO_REUSEADDR)");
    if (fcntl(this->SerSocketFd, F_SETFL, O_NONBLOCK))
        throw std::runtime_error("faild to set option (O_NONBLOCK)");
    if (bind(this->SerSocketFd, (const struct sockaddr *)&add, sizeof(add)) == -1)
        throw std::runtime_error("faild to bind socket");
    if (listen(this->SerSocketFd, SOMAXCONN) == -1)
        throw std::runtime_error("faild to listen()");
    NewPoll.fd = this->SerSocketFd;
    NewPoll.events = POLLIN;
    NewPoll.revents = 0;
    this->fds.push_back(NewPoll);
}

void Server::ServerInit(int port, std::string pass) {
    this->Port = port;
    this->Password = pass;
    this->SerSocket();
    std::cout << "Server <" << this->SerSocketFd << "> Connected" << std::endl;
    std::cout << "Waiting to accept a connection...\n";
    while (Server::Signal == false) {
        if (poll(&this->fds[0], this->fds.size(), -1) == -1 && Server::Signal == false)
            throw std::runtime_error("poll failed");
        for (size_t i = 0; i < this->fds.size(); i++) {
            if (this->fds[i].revents & POLLIN) {
                if (this->fds[i].fd == this->SerSocketFd)
                    this->AcceptNewClient();
                else
                    this->ReceiveNewData(this->fds[i].fd);
            }
        }
    }
    CloseFds();
}
