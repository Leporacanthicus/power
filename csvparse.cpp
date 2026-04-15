#include "csvparse.h"
#include <iostream>

int CsvParse(const std::string& input, std::vector<std::string>& values)
{
    std::string::size_type pos = 0;
    int                    cnt = 0;

    std::string val;
    for (;;)
    {
	if (pos == input.length())
	{
	    if (val != "")
	    {
		values.push_back(val);
		cnt++;
	    }
	    return cnt;
	}
	char c = input[pos++];
	switch (c)
	{
	case ',':
	    values.push_back(val);
	    val = "";
	    cnt++;
	    break;

	case ' ':
	case '\t':
	case '\r':
	    // Ignore spaces.
	    break;

	default:
	    val += c;
	    break;
	}
    }
}
