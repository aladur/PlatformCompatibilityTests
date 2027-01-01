/*
MIT License

Copyright (c) 2026  Wolfgang Schwotzer

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include "HostNameUtilities.h"
#include <ios>
#include <iostream>
#ifndef _WIN32
#include <boost/program_options.hpp>
#include <unicode/ucnv.h>
#endif

#ifndef _WIN32
namespace po = boost::program_options;
#endif

int main(int argc, char **argv)
{
#ifdef _WIN32
    if (argc != 2)
    {
        std::cerr <<
            "Syntax:\n"
            "    PlatformCompatibilityTests <host_name>\n";

         return 1;
    }

    const std::string hostName = argv[1];
#else
    po::options_description desc("Supported options", 80U, 56U);
    desc.add_options()
    ("help,h", "Output this help and exit")
    ("hostname,H", po::value<std::string>(), "Set hostname")
    ("encoding,e", po::value<std::string>(), "Set encoding");

    po::variables_map vm;
    po::store(po::parse_command_line(argc, argv, desc), vm);
    po::notify(vm);

    if (vm.count("help") > 0)
    {
        std::cout <<
            "PlatformCompatibilityTests\n"
            "Syntax:\n"
            "    PlatformCompatibilityTests (-h|--help)\n"
            "    PlatformCompatibilityTests (-H|--hostname) <hostname>\n\n"
            "    PlatformCompatibilityTests (-e|--encoding) <encoding>\n\n";
        std::cout << desc << std::endl;
        return 0;
    }

    if (vm.count("encoding") > 0)
    {
        std::cout << "ICU\n";
        UErrorCode status = U_ZERO_ERROR;
        const auto encoding = vm["encoding"].as<std::string>();
        UConverter* conv = ucnv_open(encoding.c_str(), &status);

        if (U_SUCCESS(status) && conv != NULL)
        {
            const auto *standardName = ucnv_getName(conv, &status);
            std::cout << " encoding: " << encoding << " standard_name: " <<
                standardName << "\n";
            ucnv_close(conv);
            return 0;
        }
        else
        {
            std::cerr << " ICU error: " << u_errorName(status) << "\n";
            return 1;
        }
    }

    if (vm.count("hostname") == 0)
    {
        std::cerr <<
            "Syntax:\n"
            "    PlatformCompatibilityTests (-h|--hostname) <host_name>\n"
            "    PlatformCompatibilityTests (-e|--encoding) <encoding>\n";
        return 1;
    }

    const auto hostName = vm["hostname"].as<std::string>();
#endif

    std::cout <<
        "HostNameUtilities" << std::endl <<
        " hostname=" << GetHostName() << std::endl <<
        " hostnameCLI=" << GetHostNameCLI() << std::endl <<
        " domainname=" << GetDomainName() << std::endl <<
        " domainnameCLI=" << GetDomainNameCLI() << std::endl <<
        " fullyqualifieddomainname=" << GetFullyQualifiedDomainName() <<
        std::endl <<
        " fullyqualifieddomainnameCLI=" << GetFullyQualifiedDomainNameCLI() <<
        std::endl <<
        " canresolvehostname=" << std::boolalpha <<
            CanResolveHostName(hostName) << " hostname=" << hostName <<
        std::endl;

#ifdef _WIN32
    const char *hostsFile = "C:\\\\Windows\\\\System32\\\\drivers\\\\etc\\\\hosts";
    std::string command = std::string("type ") + hostsFile;
#else
    const char *hostsFile = "/etc/hosts";
    std::string command = std::string("cat ") + hostsFile;
#endif

    std::cout <<
        "Contents of " << hostsFile << std::endl <<
        ExecuteCommand(command.c_str()) << std::endl << std::endl;

    return 0;
}

