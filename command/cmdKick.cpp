#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"
#include "../channel/Channel.hpp"

void ft_split(std::vector<std::string> args, std::vector<std::string> &v_channels, std::vector<std::string> &v_users)
{
	std::stringstream _channels(args[0]);
	std::string chan;
	while (getline(_channels, chan, ','))
		v_channels.push_back(chan);

	std::stringstream _users(args[1]);
	std::string us;
	while (getline(_users, us, ','))
		v_users.push_back(us);
}

int checkChannels(std::string channel)
{
	if (channel.empty())
		return (0);
	if (channel[0] != '#')
		return (0);
	return (1);
}

static int check_is_exists_channel(std::string &name_channel, std::vector<Channel> &group)
{
	for (size_t i = 0; i < group.size(); i++)
	{
		if (name_channel == group[i].get_name())
			return (1);
	}
	return (0);
}

void rmv_client_from_channel(Channel &channel, std::string user, Client *client)
{
	std::vector<Client *> clients = channel.get_client();
	int j = -1, k = -1;
	for (size_t i = 0; i < clients.size(); i++)
	{
		if (user == clients[i]->getNickname())
		{
			j = i;
			break;
		}
	}
	std::vector<Client *> admins = channel.get_admin();
	for (size_t i = 0; i < admins.size(); i++)
	{
		if (user == admins[i]->getNickname())
		{
			k = i;
			break;
		}
	}
	channel.removeMember(j, k, client);
}

static int check_issuer_is_in_channel(Channel &channel, std::string user, int flag, Client *client, std::string channelName)
{
	std::vector<Client *> clients = channel.get_client();
	int check_is_in = 0;
	for (size_t i = 0; i < clients.size(); i++)
	{
		if (user == clients[i]->getNickname())
		{
			check_is_in = 1;
			break;
		}
	}

	if (check_is_in == 0)
	{
		std::string errorMsg = ": 441 " + user + " " + channelName + " :They aren't on that channel\r\n";
		send(client->getFd(), errorMsg.c_str(), errorMsg.length(), 0);
		return (check_is_in);
	}
	if (flag == 1)
	{
		check_is_in = 0;
		std::vector<Client *> admins = channel.get_admin();
		for (size_t i = 0; i < admins.size(); i++)
		{
			if (user == admins[i]->getNickname())
				return 1;
		}
		std::string errorMsg = ": 482 " + user + " " + channelName + " :You're not channel operator\r\n";
		send(client->getFd(), errorMsg.c_str(), errorMsg.length(), 0);
	}
	return (check_is_in);
}

void Server::handleKick(Client *client, std::vector<std::string> &args, std::vector<Channel> &group)
{
	if (!client->isRegistered())
	{
		sendReply(client, "451", " :You have not registered");
		return;
	}

	std::string reason;
	std::map<std::string, std::vector<std::string> > list;
	std::map<std::string, std::vector<std::string> >::iterator it;

	if (args.size() < 2)
	{
		sendReply(client, "461", " KICK :Not enough parameters");
		return;
	}

	std::vector<std::string> v_channels;
	std::vector<std::string> v_users;

	ft_split(args, v_channels, v_users);

	for (size_t i = 0; i < v_channels.size(); i++)
	{
		if (!checkChannels(v_channels[i]))
			sendReply(client, "403", " :No such channel");
		if (check_is_exists_channel(v_channels[i], group) == 0)
			sendReply(client, "403", " :No such channel");
		list[v_channels[i]] = v_users;
	}

	for (size_t i = 2; i < args.size(); i++)
	{
		if (i > 2)
			reason += " ";
		reason += args[i] + " ";
	}

	it = list.begin();
	for (size_t i = 0; i < list.size(); i++)
	{
		for (size_t j = 0; j < group.size(); j++)
		{
			if (it->first == group[j].get_name())
			{
				for (size_t k = 0; k < it->second.size(); k++)
				{
					if (check_issuer_is_in_channel(group[j], client->getNickname(), 1, client, args[0]) == 1)
					{
						if (check_issuer_is_in_channel(group[j], it->second[k], 0, client, args[0]) == 1)
						{
							std::string kicker = client->getNickname();
							std::string channel = args[0];
							std::string kickedUser = args[1];
							std::string reason = (args.size() > 2) ? args[2] : "No reason given";

							std::string msg = ":" + kicker + " KICK " + channel + " " + kickedUser + " :" + reason + "\r\n";
							group[j].broadcast(*client, msg);
							rmv_client_from_channel(group[j], it->second[k], client);
						}
					}
					else
					{
						break;
					}
				}
			}
		}
		it++;
	}
}