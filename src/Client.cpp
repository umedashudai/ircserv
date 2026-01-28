/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/18 13:39:25 by shuu              #+#    #+#             */
/*   Updated: 2026/01/28 14:42:07 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Client.hpp"

Client::Client(void) {}

int Client::GetFd(void) {
    return this->Fd;
}

void Client::SetFd(int fd) {
    this->Fd = fd; 
}

void Client::setIpAdd(std::string ipadd) {
    this->IPadd = ipadd; 
}

std::string Client::getIpAdd(void) {
    return this->IPadd;
}

bool Client::getRegistered(void) {
    return this->registered;
}

void Client::setRegistered(bool Registered) {
    this->registered = Registered;
}

std::string Client::GetNick(void) {
    return this->nickname;
}

void Client::SetNick(std::string nickname) {
    this->nickname = nickname;
}

std::string Client::GetUser(void) {
    return this->username;
}

void Client::SetUser(std::string username) {
    this->username = username;
}

bool Client::getLogedIn(void) {
    return this->logined;
}

void Client::setLogedIn(bool LogedIn) {
    this->logined = LogedIn;
}

bool Client::GetInvitedChannel(std::string &ChName) {
	for (size_t i = 0; i < this->ChannelsInvite.size(); i++){
		if (this->ChannelsInvite[i] == ChName)
			return true;
	}
	return false;
}

std::string Client::getBuffer(void) {
    return this->buffer;
}

std::string Client::getHostname(void) {
	std::string hostname = this->GetNick() + "!" + this->GetUser();
	return hostname;
}

void Client::setBuffer(std::string recived) {
    this->buffer += recived;
}

void Client::clearBuffer(void) {
    this->buffer.clear();
}

void Client::AddChannelInvited(std::string &chname) {
	this->ChannelsInvite.push_back(chname);
}

void Client::RmChannelInvited(std::string &chname) {
	for (size_t i = 0; i < this->ChannelsInvite.size(); i++){
		if (this->ChannelsInvite[i] == chname)
			{this->ChannelsInvite.erase(this->ChannelsInvite.begin() + i); return;}
	}
}
