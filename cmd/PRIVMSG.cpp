/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PRIVMSG.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/26 17:54:40 by shuu              #+#    #+#             */
/*   Updated: 2026/01/28 15:09:51 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Server.hpp"

void Server::FindPM(std::string cmd, std::string tofind, std::string &str) {
    size_t i = 0;

    for (; i < cmd.size(); i++) {
        if (cmd[i] != ' ') {
            std::string tmp;
            for (; i < cmd.size() && cmd[i] != ' '; i++)
                tmp += cmd[i];
            if (tmp == tofind)
                break;
            else
                tmp.clear();
        }
    }
}

std::string Server::SplitCmdPM(std::string &cmd, std::vector<std::string> &tmp) {
    std::stringstream ss(cmd);
    std::string str, msg;
    int count = 2;

    while (ss >> str && count--)
        tmp.push_back(str);
    if (tmp.size() != 2)
        return std::string("");
    this->FindPM(cmd, tmp[1], msg);
    return msg;
}

std::string Server::SplitCmdPrivmsg(std::string cmd, std::vector<std::string> &tmp) {
    std::string str = this->SplitCmdPM(cmd, tmp);

    if (tmp.size() != 2) {
        tmp.clear();
        return std::string("");
    }
    tmp.erase(tmp.begin());
    std::string str1 = tmp[0];
    std::string str2;
    tmp.clear();
    for (size_t i = 0; i < tmp.size(); i++) {
        if (tmp[i].empty())
        tmp.erase(tmp.begin() + i--);
    }
    if (str[0] == ':')
        str.erase(str.begin());
    else {
        for (size_t i = 0; i < str.size(); i++) {
            if (str[i] == ' ') {
                str = str.substr(0, i);
                break;
            }
        }
    }
    return str;
}

void	Server::CheckForChannels_Clients(std::vector<std::string> &tmp, int fd) {
	for(size_t i = 0; i < tmp.size(); i++){
		if (tmp[i][0] == '#') {
			tmp[i].erase(tmp[i].begin());
			if(!GetChannel(tmp[i])) {
                senderror(401, "#" + tmp[i], GetClient(fd)->GetFd(), " :No such nick/channel\r\n");
                tmp.erase(tmp.begin() + i);
                i--;
            }
			else if (!GetChannel(tmp[i])->GetClientInChannel(GetClient(fd)->GetNick())) {
                senderror(404, GetClient(fd)->GetNick(), "#" + tmp[i], GetClient(fd)->GetFd(), " :Cannot send to channel\r\n"); 
                tmp.erase(tmp.begin() + i); 
                i--;
            }
			else
                tmp[i] = "#" + tmp[i];
		}
		else{
			if (!GetClient(tmp[i]))
				{senderror(401, tmp[i], GetClient(fd)->GetFd(), " :No such nick/channel\r\n"); tmp.erase(tmp.begin() + i); i--;}
		}
	}
}

void Server::PRIVMSG(int fd, std::string cmd) {
    std::vector<std::string> tmp;
    std::string message = this->SplitCmdPrivmsg(cmd, tmp);
    if (!tmp.size()) {
        this->senderror(411, GetClient(fd)->GetNick(), GetClient(fd)->GetFd(), " :No recipient given (PRIVMSG)\r\n");
        return ;
    }
    if (message.empty()) {
        this->senderror(412, GetClient(fd)->GetNick(), GetClient(fd)->GetFd(), " :No text to send\r\n");
        return ;
    }
    if (tmp.size() > 10) {
	    senderror(407, GetClient(fd)->GetNick(), GetClient(fd)->GetFd(), " :Too many recipients\r\n");
        return ;
    }
    this->CheckForChannels_Clients(tmp, fd);
    for (size_t i = 0; i < tmp.size(); i++){// send the message to the clients and channels
		if (tmp[i][0] == '#'){
			tmp[i].erase(tmp[i].begin());
			std::string resp = ":" + GetClient(fd)->GetNick() + "!~" + GetClient(fd)->GetUser() + "@localhost PRIVMSG #" + tmp[i] + " :" + message + "\r\n";
			this->GetChannel(tmp[i])->sendTo_all(resp, fd);
		}
		else{
			std::string resp = ":" + GetClient(fd)->GetNick() + "!~" + GetClient(fd)->GetUser() + "@localhost PRIVMSG " + tmp[i] + " :" + message + "\r\n";
			_sendResponse(resp, GetClient(tmp[i])->GetFd());
		}
	}
}