// Split.cc -- Split a data file into separate files, per run.

/*
 * Copyright (C) 2004 Tudor Hulubei <tudor@hulubei.net>.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as
 * published by the Free Software Foundation; either version 2, or (at
 * your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA,
 * 02111-1307, USA.
 */

// $Id: Split.cc,v 1.13 2009/04/28 00:08:21 tudor Exp $

#include <cstdlib>
#include <cstring>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <sys/stat.h>
#include <sys/types.h>

#ifdef _MSC_VER
#include <direct.h>
#define sys_mkdir(directory, mode) _mkdir(directory)
#define sys_rmdir(directory) _rmdir(directory)
#else // !_MSC_VER
#define sys_mkdir(directory, mode) mkdir(directory, 0755)
#define sys_rmdir(directory) rmdir(directory)
#endif // !_MSC_VER

using namespace std;


int
main(int argc, char* argv[])
{
    char* program = argv[0];
    const size_t size = 1024 * 1024 * sizeof(char);
    char* line = new char[size + sizeof(char)];
    int files = 1000;
    if (argc == 2)
        files = atoi(argv[1]);

    size_t index = 0;
    size_t directory_index = 0;
    ofstream* file = 0;

    sys_mkdir("raw", 0755);
    sys_mkdir("raw/00000000", 0755);
    while (cin.getline(line, size))
    {
        if (strstr(line, "Puzzle Problem Solver") ||
            strstr(line, "Quasi-Group Problem Solver") ||
            strstr(line, "Queens Problem Solver") ||
            strstr(line, "Random Problem Solver") ||
            strstr(line, "RLFAP Problem Solver") ||
            strstr(line, "Spheres Problem Solver") ||
            strstr(line, "Puzzle(") ||
            strstr(line, "QuasiGroup(") ||
            strstr(line, "Queens(") ||
            strstr(line, "Random(") ||
            strstr(line, "RLFAP(") ||
            strstr(line, "Spheres("))
        {
            if (!file)
            {
                ostringstream name;
                name << "raw/" << setw(8) << setfill('0') << directory_index
                     << "/instance-" << setw(8) << setfill('0')
                     << index << ".txt";
                string s = name.str();
                file = new ofstream(s.c_str());
                if (!file)
                {
                    cerr << program << ": Can't open file " << s << endl;
                    return 13;
                }
            }

            *file << line << endl;
        }
        else if (strstr(line, "End of instance"))
        {
            if (file)
                *file << line << endl;
            else
            {
                cerr << program << ": Invalid input file!" << endl;
                return 13;
            }
            delete file;
            file = 0;
            index++;
            if ((index % files) == 0)
            {
                directory_index++;
                ostringstream name;
                name << "raw/" << setw(8) << setfill('0') << directory_index;
                string s = name.str();
                sys_mkdir(s.c_str(), 0755);
            }
        }
        else
        {
            if (file)
                *file << line << endl;
        }
    }

    {
        // A little bit of cleaning up.  These will silently fail if
        // the directories are not empty, which is what we want.
        sys_rmdir("raw/00000000");
        ostringstream name;
        name << "raw/" << setw(8) << setfill('0') << directory_index;
        string s = name.str();
        sys_mkdir(s.c_str(), 0755);
        sys_rmdir(s.c_str());
    }

    delete line;
    return 0;
}
