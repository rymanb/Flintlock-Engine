//------------------------------------------------------------------------------
//
// File Name:	ReadHelper.cpp
// Author(s):	Riley Durbin
// Class: GAM 200
//
// Copyright ? 2022 DigiPen (USA) Corporation.
//
//------------------------------------------------------------------------------

//******************************************************************************//
// Includes																        //
//******************************************************************************//
#include "stdafx.h"
#include "JsonHelper.h"


//******************************************************************************//
// Public Variables															    //
//******************************************************************************//

//******************************************************************************//
// Function Definitions													        //
//******************************************************************************//

// Reads each set of numbers in str separated by ", " and puts them each in list


void JsonHelper::StringToUIList(std::vector<unsigned int>& list, const std::string& str)
{
    // Converts string to individual frame numbers
    int i = 0;
    std::string buff;
    int numDigits = 0;
    while (i < str.size())
    {
        if (str[i] != 32 && str[i] != 44) // Not a space or comma
            buff.append(str, i, 1);
        {
        }
        // If anything in current number, and read entire number
        if (buff.size() > 0 && (i + 1 == str.size() || str[i + 1] == 32 || str[i + 1] == 44)) // Ascii is comma, space
        {
            list.push_back(unsigned int(atoi(buff.c_str())));
            buff.clear();
        }
        i++;
    }
}

void JsonHelper::UIListToString(std::string& str, const std::vector<unsigned int>& list)
{
    for (int i = 0; i < list.size(); ++i)
    {
        // Appends frame to string
        int frame = (int)list[i];
        str += std::to_string(frame);

        // Adds separating comma and space
        if (i + 1 < list.size()) // If not the last number
        {
            std::string temp = ",";
            str += temp;
            temp = " ";
            str += temp;
        }
    }
}

void JsonHelper::StringToStringList(std::vector<std::string>& list, const std::string& str)
{
    // Converts string to individual strings
    int i = 0;
    std::string buff;
    int numDigits = 0;
    while (i < str.size())
    {
        if (str[i] != 32 && str[i] != 44) // Not a space or comma
            buff.append(str, i, 1);
        {
        }
        // If anything in current number, and read entire number
        if (buff.size() > 0 && (i + 1 == str.size() || str[i + 1] == 32 || str[i + 1] == 44)) // Ascii is comma, space
        {
            list.push_back(buff);
            buff.clear();
        }
        i++;
    }
}

void JsonHelper::StringListToString(std::string& str, const std::vector<std::string>& list)
{
    for (int i = 0; i < list.size(); ++i)
    {
        // Appends list string to string
        str.append(list[i]);

        // Adds separating comma and space
        if (i + 1 < list.size()) // If not the last number
        {
            std::string temp = ",";
            str.append(1, temp.c_str()[0]);
            temp = " ";
            str.append(1, temp.c_str()[0]);
        }
    }
}
