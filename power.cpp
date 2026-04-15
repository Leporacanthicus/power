#include "csvparse.h"
#include <cassert>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

#include "ratio.h"

int lineno;

struct PowerData
{
    int   rpm;
    float hp;
    float torque;
};

struct SpeedData
{
    int   rpm;
    float speeds[6];
};

const Ratio primary{ 62, 37 };
float       pf;

// meter per second to mph.
constexpr float mstomph = 3600.f / 1609.f;

const Ratio gears[6] = { { 43, 14 }, { 33, 15 }, { 34, 20 }, { 34, 24 }, { 32, 25 }, { 31, 28 } };

constexpr float wheelRadius = 656.0f / 2.0;
// Circumference of wheel in meters.
constexpr float wheelCirc = 2 * wheelRadius * float(M_PI) / 1000.0f;

std::map<int, PowerData> powerMap;

float SpeedForGearing(const float ratio, int rpm)
{
    const float rps = rpm / 60.0f;
    return mstomph * wheelCirc * rps / (pf * ratio);
}

int RPMFromSPeed(const float ratio, int speed)
{
    const float wheelRps = speed / (mstomph * wheelCirc);
    return 60 * wheelRps * ratio * pf;
}

int TorqueFromRPM(const float ratio, int rpm)
{
    auto it = powerMap.lower_bound(rpm);
    if (it == powerMap.end())
    {
	return 0;
    }
    if (rpm < powerMap.begin()->second.rpm)
    {
	return 0;
    }
    return it->second.torque * ratio * pf;
}

PowerData parse(const std::string& line)
{
    PowerData                d{};
    std::vector<std::string> values;

    int c = CsvParse(line, values);
    if (c != 3)
    {
	std::cout << "Incorrect number of elements (got " << c << " expected 3)  in line " << lineno
	          << std::endl;
	if (c > 0)
	{
	    std::cout << "Last element: '" << values[c - 1] << "'" << std::endl;
	}
    }
    else
    {
	if (values[1] == "")
	    return d;
	try
	{
	    d.rpm = std::stof(values[0]) * 1000;
	    d.hp = std::stof(values[1]);
	    d.torque = std::stof(values[2]);
	}
	catch (std::exception& e)
	{
	    std::cout << "Exception caught: " << e.what() << " Line: " << lineno << std::endl;
	    for (auto v : values)
	    {
		std::cout << "'" << v << "'";
	    }
	    exit(1);
	}
    }

    return d;
}

int main(/*int argc, char **argv*/)
{
    std::ifstream in("Runfile_5.csv");
    std::string   line;
    // First line is "header", so read that and ignore.
    bool skipFirst = true;
    int  lastRPM = 0;

    while (std::getline(in, line))
    {
	lineno++;
	if (skipFirst)
	{
	    skipFirst = false;
	    continue;
	}
	PowerData d = parse(line);
	// Skip slowing down RPM's.
	if (lastRPM < d.rpm)
	{
	    lastRPM = d.rpm;
	    const auto [it, success] = powerMap.insert({ d.rpm, d });
	    if (!success)
	    {
		std::cout << "Failed to insert power data" << std::endl;
		exit(1);
	    }
	}
    }

    Ratio final;

    while (std::cin >> final)
    {
	pf = primary * final;

	std::cout << "Primary:" << primary << std::endl;
	std::cout << "Gears:";
	for (const auto g : gears)
	{
	    std::cout << g << " ";
	}
	std::cout << std::endl << "Final:" << final << std::endl;

	for (int i = 30; i < 150; i += 5)
	{
	    std::cout << i << ", ";
	    for (auto g : gears)
	    {
		int   rpm = RPMFromSPeed(g, i);
		float torque = TorqueFromRPM(g, rpm);
		std::cout << torque << ", ";
	    }
	    std::cout << std::endl;
	}
    }
}
