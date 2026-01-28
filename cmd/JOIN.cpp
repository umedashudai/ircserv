/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   JOIN.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 21:55:04 by shuu              #+#    #+#             */
/*   Updated: 2026/01/28 15:08:06 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Server.hpp"

bool Server::SplitJoin(std::vector<std::pair<std::string, std::string>> &token, std::string cmd, int fd) {
    std::vector<std::string> tmp;
    std::string ChStr, PassStr, buff;
    std::istringstream iss(cmd);

    while (iss >> cmd)
        tmp.push_back(cmd);
    if (tmp.size() < 2) {
        token.clear();
        return false;
    }
    tmp.erase(tmp.begin());
    ChStr = tmp[0];
    tmp.erase(tmp.begin());
    if (!tmp.empty()) {
        PassStr = tmp[0];
        tmp.clear();
    }
    for (size_t i = 0; i < ChStr.size(); i++) {
        if (ChStr[i] == ',') {
            token.push_back(std::make_pair(buff, ""));
            buff.clear();
        }
        else
            buff += ChStr[i];
    }
    token.push_back(std::make_pair(buff, ""));
    if (!PassStr.empty()) {
        size_t j = 0;
        buff.clear();
        for (size_t i = 0; i < PassStr.size(); i++) {
            if (PassStr[i] == ',') {
                token[j].second = buff;
                buff.clear();
                j++;
            }
            else
                buff += PassStr[i];
        }
        token[j].second = buff;
    }
    for (size_t i = 0; i < token.size(); i++) {
        if (token[i].first.empty())
            token.erase(token.begin() + i--);
    }
    for (size_t i = 0; i < token.size(); i++) {
        if (*(token[i].first.begin()) != '#') {
            this->senderror(476, this->GetClient(fd)->GetNick(), this->GetClient(fd)->GetFd(), " :Invalid channel name\r\n");
            token.erase(token.begin() + i--);
        }
        else
            token[i].first.erase(token[i].first.begin());
    }
    return true;
}

int Server::SearchForClients(std::string nickname) {
    int count = 0;
    for (size_t i = 0; i < this->channels.size(); i++) {
        if (this->channels[i].GetClientInChannel(nickname))
            count++;
    }
    return count;
}

bool IsInvited(Client *cli, std::string ChName, int flag) {
    if (cli->GetInvitedChannel(ChName)) {
        if (flag == 1)
            cli->RmChannelInvited(ChName);
            return true;
    }
    return false;
}

void Server::ExistCh(std::vector<std::pair<std::string, std::string>> &token, int i, int j, int fd) {
    if (this->channels[j].GetClientInChannel(this->GetClient(fd)->GetNick()))
        return ;
    if (this->SearchForClients(this->GetClient(fd)->GetNick()) >= 10) {
            this->senderror(405, this->GetClient(fd)->GetNick(), this->GetClient(fd)->GetFd(), " :You have joined too many channels\r\n");
            return;
    }
    if (!this->channels[j].GetPassword().empty() && this->channels[j].GetPassword() != token[i].second) {// ERR_BADCHANNELKEY (475) // if the password is incorrect
		if (!IsInvited(GetClient(fd), token[i].first, 0)) {
                senderror(475, GetClient(fd)->GetNick(), "#" + token[i].first, GetClient(fd)->GetFd(), " :Cannot join channel (+k) - bad key\r\n");
                return;
            }
	}
	if (this->channels[j].GetInviteOnly()) {
		if (!IsInvited(GetClient(fd), token[i].first, 1)) {   
                senderror(473, GetClient(fd)->GetNick(), "#" + token[i].first, GetClient(fd)->GetFd(), " :Cannot join channel (+i)\r\n");
                return;
            }
	}
	if (this->channels[j].GetLimit() && this->channels[j].GetClientsNumber() >= this->channels[j].GetLimit()) {
            senderror(471, GetClient(fd)->GetNick(), "#" + token[i].first, GetClient(fd)->GetFd(), " :Cannot join channel (+l)\r\n");
            return;
        }
	// add the client to the channel
	Client *cli = GetClient(fd);
	this->channels[j].add_client(*cli);
	if(channels[j].GetTopicName().empty())
		_sendResponse(RPL_JOINMSG(GetClient(fd)->getHostname(),GetClient(fd)->getIpAdd(),token[i].first) + \
			RPL_NAMREPLY(GetClient(fd)->GetNick(),channels[j].GetName(),channels[j].clientChannel_list()) + \
			RPL_ENDOFNAMES(GetClient(fd)->GetNick(),channels[j].GetName()),fd);
	else
		_sendResponse(RPL_JOINMSG(GetClient(fd)->getHostname(),GetClient(fd)->getIpAdd(),token[i].first) + \
			RPL_TOPICIS(GetClient(fd)->GetNick(),channels[j].GetName(),channels[j].GetTopicName()) + \
			RPL_NAMREPLY(GetClient(fd)->GetNick(),channels[j].GetName(),channels[j].clientChannel_list()) + \
			RPL_ENDOFNAMES(GetClient(fd)->GetNick(),channels[j].GetName()),fd);
    channels[j].sendTo_all(RPL_JOINMSG(GetClient(fd)->getHostname(),GetClient(fd)->getIpAdd(),token[i].first), fd);
}

void Server::NotExistCh(std::vector<std::pair<std::string, std::string> >&token, int i, int fd)
{
	if (SearchForClients(GetClient(fd)->GetNick()) >= 10)//ERR_TOOMANYCHANNELS (405) // if the client is already in 10 channels
		{senderror(405, GetClient(fd)->GetNick(), GetClient(fd)->GetFd(), " :You have joined too many channels\r\n"); return;}
	Channel newChannel;
	newChannel.SetName(token[i].first);
	newChannel.add_admin(*GetClient(fd));
	newChannel.set_createiontime();
	this->channels.push_back(newChannel);
	// notifiy thet the client joined the channel
    _sendResponse(RPL_JOINMSG(GetClient(fd)->getHostname(),GetClient(fd)->getIpAdd(),newChannel.GetName()) + \
        RPL_NAMREPLY(GetClient(fd)->GetNick(),newChannel.GetName(),newChannel.clientChannel_list()) + \
        RPL_ENDOFNAMES(GetClient(fd)->GetNick(),newChannel.GetName()),fd);
}

void Server::JOIN(int fd, std::string cmd) {
    std::vector<std::pair<std::string, std::string>> token;
    if (!this->SplitJoin(token, cmd, fd)) {
        this->senderror(461, GetClient(fd)->GetNick(), GetClient(fd)->GetFd(), " :Not enough parameters\r\n");
        return;
    }
    if (token.size() > 10) {
	    senderror(407, GetClient(fd)->GetNick(), GetClient(fd)->GetFd(), " :Too many channels\r\n");
        return;
    }
    for (size_t i = 0; i < token.size(); i++){
		bool flag = false;
		for (size_t j = 0; j < this->channels.size(); j++){
			if (this->channels[j].GetName() == token[i].first){
				this->ExistCh(token, i, j, fd);
				flag = true;
                break;
			}
		}
		if (!flag)
			this->NotExistCh(token, i, fd);
	}
}