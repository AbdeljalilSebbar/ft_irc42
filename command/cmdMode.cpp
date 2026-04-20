#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"

void ft_split(std::string line, std::vector<std::string> &params)
{
    std::stringstream _params(line);
    std::string pr;
    while (getline(_params, pr, ' '))
        params.push_back(pr);
}

int ft_need_param(char c)
{
    if (c == 'o' || c == 'o' || c == 'l' || c == 'k')
        return (1);
    if (c == 'k' || c == 'l' || c == 'l' || c == 't' || c == 't' || c == 'i')
        return (2);
    return (0);
}

void Server::handleMode(Client *client, std::vector<std::string> &args, std::vector<Channel> &group, std::vector<Client *> users)
{
    (void)users;

    if (!client->isRegistered())
    {
        sendReply(client, "451 ", " :You have not registered");
        return;
    }
    std::multimap<std::string, std::string>::iterator it;

    std::multimap<std::string, std::string> list;

    std::string target;
    std::string modestring;
    std::vector<std::string> params;
    std::string line;
    size_t k = 2;
    int signFlag = 0;
    bool flagNanParam = false;

    for (size_t i = 0; i < args.size(); i++)
    {
        if (i >= 1)
            line += " ";
        line += args[i];
    }

    ft_split(line, params);

    if (params.size() >= 1)
    {
        target = params[0];
        modestring = params[1];
    }
    bool flagNan = false;
    if (params.size() >= 2)
    {
        for (size_t i = 1; i <= 1; i++)
        {
            for (size_t j = 0; j < modestring.size(); j++)
            {
                if (modestring[j] == '+')
                {
                    signFlag = 1;
                    continue;
                }
                else if (modestring[j] == '-')
                {
                    signFlag = 0;
                    continue;
                }

                char modechar = modestring[j];
                std::string key = (signFlag ? '+' : '-') + std::string(1, modechar);
                std::string value = "NanParam";
                flagNanParam = false;

                int need = ft_need_param(modechar);
                if (need == 1)
                {
                    if (modechar == 'l' && signFlag == 0)
                    {
                        value = "NanParam";
                        flagNanParam = true;
                    }
                    else if (modechar == 'k' && signFlag == 0)
                    {
                        value = "NanParam";
                        flagNanParam = true;
                    }
                    else
                    {
                        if (k < args.size())
                        {
                            value = params[k++];
                        }
                        else
                        {
                            value = "Nan";
                            flagNan = true;
                        }
                    }
                }
                else
                {
                    value = "NanParam";
                    flagNanParam = true;
                }

                list.insert(std::make_pair(key, value));
            }
        }
    }

    if (modestring.size() != 1)
    {
        size_t i = 0;
        Channel *chanel = NULL;
        bool noChannelFlag = false;
        while (i < group.size())
        {
            if (group[i].get_name() == target)
            {
                chanel = &group[i];
                noChannelFlag = true;
                break;
            }
            i++;
        }
        if (group.size() <= 0 || noChannelFlag == false)
        {
            std::string msg = ":403 " + client->getNickname() + " " + target + " :No such channel\r\n";
            send(client->getFd(), msg.c_str(), msg.size(), 0);
            return;
        }

        size_t j = 0;
        bool isAdmin = false;
        while (j < group[i].get_admin().size())
        {
            if (group[i].get_admin()[j]->getNickname() == client->getNickname())
            {
                isAdmin = true;
                break;
            }
            j++;
        }

        size_t x = 0;
        size_t x1 = 0;

        bool isInchanel = false;

        while (x < group.size())
        {
            x1 = 0;
            if (group[x].get_name() == args[0])
            {
                while (x1 < group[x].get_client().size())
                {
                    if (group[x].get_client()[x1]->getNickname() == client->getNickname())
                    {
                        isInchanel = true;
                        break;
                    }
                    x1++;
                }
            }
            x++;
        }
        if (isInchanel == false)
        {
            std::string msg = ":442 " + client->getNickname() + " " + group[j].get_name() + " :You're not on that channel\r\n";
            send(client->getFd(), msg.c_str(), msg.size(), 0);
            return;
        }

        if (isAdmin == false)
        {
            std::string msg = ":482 " + client->getNickname() + " " + group[j].get_name() + " :You're not channel operator\r\n";
            send(client->getFd(), msg.c_str(), msg.size(), 0);
            return;
        }

        for (it = list.begin(); it != list.end(); ++it)
        {
            if (it->first == "+i" && flagNanParam == true)
            {
                chanel->setInviteFlag(true);
                std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + "\r\n";
                chanel->broadcast(*client, msg);
                send(client->getFd(), msg.c_str(), msg.size(), 0);
            }
            else if (it->first == "-i" && flagNanParam == true)
            {
                chanel->setInviteFlag(false);
                std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + "\r\n";
                chanel->broadcast(*client, msg);
                send(client->getFd(), msg.c_str(), msg.size(), 0);
            }

            else if (it->first == "+k")
            {
                if (it->second == "Nan" && flagNan == true)
                {
                    std::string msgErr = ":461 " + client->getNickname() + " " + group[j].get_name() + " MODE :Not enough parameters\r\n";
                    send(client->getFd(), msgErr.c_str(), msgErr.size(), 0);
                }
                else
                {
                    chanel->set_password(it->second);
                    std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + " " + it->second + "\r\n";
                    chanel->broadcast(*client, msg);

                    send(client->getFd(), msg.c_str(), msg.size(), 0);
                }
            }
            else if (it->first == "-k" && flagNanParam == true)
            {
                chanel->set_password("");
                std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + " *" + "\r\n";
                chanel->broadcast(*client, msg);
                send(client->getFd(), msg.c_str(), msg.size(), 0);
            }
            else if (it->first == "+o")
            {
                if (it->second == "Nan" && flagNan == true)
                {
                    std::string msgErr = ":461 " + client->getNickname() + " " + group[j].get_name() + " MODE :Not enough parameters\r\n";
                    send(client->getFd(), msgErr.c_str(), msgErr.size(), 0);
                }
                else
                {
                    size_t count = 0;
                    bool flag_isUser = false;
                    while (count < chanel->get_client().size())
                    {
                        if (it->second == chanel->get_client()[count]->getNickname())
                        {
                            flag_isUser = true;
                            size_t countAd = 0;
                            bool isOp = false;
                            while (countAd < chanel->get_admin().size())
                            {
                                if (it->second == chanel->get_admin()[countAd]->getNickname())
                                {
                                    isOp = true;
                                    break;
                                }
                                countAd++;
                            }
                            if (isOp == false)
                            {
                                chanel->set_admin(*chanel->get_client()[count]);
                                std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + " " + it->second + "\r\n";
                                chanel->broadcast(*client, msg);
                                send(client->getFd(), msg.c_str(), msg.size(), 0);
                            }
                        }
                        count++;
                    }
                    if (flag_isUser == false)
                    {
                        std::string msg = ":401 " + client->getNickname() + " " + it->second + " :No such nick\r\n";
                        send(client->getFd(), msg.c_str(), msg.size(), 0);
                    }
                }
            }
            else if (it->first == "-o")
            {
                if (it->second == "Nan" && flagNan == true)
                {
                    std::string msgErr = ":461 " + client->getNickname() + " " + group[j].get_name() + " MODE :Not enough parameters\r\n";
                    send(client->getFd(), msgErr.c_str(), msgErr.size(), 0);
                }
                else
                {
                    size_t count = 0;
                    bool flag_isUser = false;
                    while (count < chanel->get_client().size())
                    {
                        if (it->second == chanel->get_client()[count]->getNickname())
                        {
                            flag_isUser = true;
                            size_t countAd = 0;
                            bool isOp = false;
                            while (countAd < chanel->get_admin().size())
                            {
                                if (it->second == chanel->get_admin()[countAd]->getNickname())
                                {
                                    isOp = true;
                                    break;
                                }
                                countAd++;
                            }
                            if (isOp == true)
                            {
                                chanel->rm_rfOp(countAd);
                                std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + " " + it->second + "\r\n";
                                chanel->broadcast(*client, msg);
                                send(client->getFd(), msg.c_str(), msg.size(), 0);
                            }
                        }
                        count++;
                    }
                    if (flag_isUser == false)
                    {
                        std::string msg = ":401 " + client->getNickname() + " " + it->second + " :No such nick\r\n";
                        send(client->getFd(), msg.c_str(), msg.size(), 0);
                    }
                }
            }
            else if (it->first == "+t" && flagNanParam == true)
            {
                chanel->setTopicFlag(true);
                std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + "\r\n";
                chanel->broadcast(*client, msg);
                send(client->getFd(), msg.c_str(), msg.size(), 0);
            }

            else if (it->first == "-t" && flagNanParam == true)
            {
                chanel->setTopicFlag(false);
                std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + "\r\n";
                chanel->broadcast(*client, msg);
                send(client->getFd(), msg.c_str(), msg.size(), 0);
            }

            else if (it->first == "+l")
            {
                size_t i = 0;
                if (it->second[i] != '+' && isdigit(it->second[i]) == 0)
                {
                    sendReply(client, "Error ", " :Number Not Valide");
                    return;
                }
                if (it->second[i] == '+')
                {
                    i++;
                }

                while (i < it->second.size())
                {
                    if (isdigit(it->second[i]) == 0)
                    {
                        sendReply(client, "Error ", " :Number Not Valide");
                        return;
                    }
                    i++;
                }
                std::stringstream ss(it->second);
                size_t num;
                ss >> num;
                group[j].setLimit(num);
                group[j].setLimitFlag(true);
            }

            else if (it->first == "-l")
            {
                group[j].setLimitFlag(false);
                std::string msg = ":" + client->getNickname() + " MODE " + group[j].get_name() + " " + it->first + "\r\n";
                chanel->broadcast(*client, msg);
                send(client->getFd(), msg.c_str(), msg.size(), 0);
            }
        }
    }
    if (modestring.size() == 1)
    {
        std::string msg = "Error Error\n\n";
        send(client->getFd(), msg.c_str(), msg.size(), 0);
    }
}