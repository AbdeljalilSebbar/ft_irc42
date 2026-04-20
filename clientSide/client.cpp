#include "client.hpp"

Client::Client( int fd, const std::string& host ):
	_acceptFd(fd),
	_hostName(host),
	_passGiven(false),
	_nickSet(false),
	_userSet(false),
	_isRegistered(false),
	_isOperator(false)
{
	std::cout << "the client HOST: `" << host << "` Created!" << std::endl;
}
Client::Client( void ):
	_acceptFd(-1),
	_hostName(),
	_passGiven(false),
	_nickSet(false),
	_userSet(false),
	_isRegistered(false),
	_isOperator(false)
{
}
Client::~Client( void )
{
	if (_acceptFd != -1)
		close(_acceptFd);
	std::cout << "the client HOST: `" << this->_hostName << "` Destructor!" << std::endl;
}

int                 Client::getFd() const {
	return this->_acceptFd;
}

std::string&  Client::getRecvBuffer() {
	return this->_recvBuffer;
}

const std::string&  Client::getNickname() const {
	return this->_nickname;
}

const std::string&  Client::getUsername() const {
	return this->_username;
}

const std::string   Client::getHostmask() const {
	return this->_hostName;
}

bool                Client::isRegistered() const {
	return this->_isRegistered;
}

bool                Client::isOperator() const {
	return this->_isOperator;
}

bool                Client::isPassGiven() const {
	return this->_passGiven;
}

bool                Client::isNickName() const {
	return this->_nickSet;
}

void	Client::setNickname(const std::string& nick) {
	this->_nickname = nick;
	this->_nickSet = true;
}

void	Client::setUsername(const std::string& user, const std::string& realname) {
	this->_username = user;
	this->_realname = realname;
	this->_userSet = true;
}

void	Client::setPassGiven(bool state) {
	this->_passGiven = state;
}

void	Client::setOperatorStatus(bool state) {
	this->_isOperator = state;
}

void	Client::checkRegistration( void ) {
	if (this->_passGiven && this->_nickSet && this->_userSet)
		this->_isRegistered = true;
	else
		this->_isRegistered = false;
}

void	Client::appendToRecvBuffer( const char *data, ssize_t bytesRead ) {
	if (bytesRead > 0) {
		this->_recvBuffer.append(data, bytesRead);
	}
}
