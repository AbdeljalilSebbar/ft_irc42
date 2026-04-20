#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <queue>
#include <vector>

class Client
{
private:
	int _acceptFd;
	std::string _nickname;
	std::string _username;
	std::string _realname;
	std::string _hostName;
	std::string _recvBuffer; 
	bool _passGiven;
	bool _nickSet;
	bool _userSet;
	bool _isRegistered;
	bool _isOperator;
public:
	Client( int fd, const std::string &host );
	~Client( void );
	Client( void );
	int	getFd( void ) const;
	std::string	&getRecvBuffer( void );
	const std::string	&getNickname( void ) const;
	const std::string	&getUsername( void ) const;
	const std::string	getHostmask( void ) const;
	bool	isRegistered( void ) const;
	bool	isOperator( void ) const;
	bool	isPassGiven( void ) const;
	bool    isNickName( void ) const;
	void	setNickname( const std::string &nick );
	void	setUsername( const std::string &user, const std::string &realname );
	void	setPassGiven( bool state );
	void	setOperatorStatus( bool state );
	void	checkRegistration();
	void	appendToRecvBuffer( const char *data, ssize_t bytesRead );
};

#endif