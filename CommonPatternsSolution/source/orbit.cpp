#include <iostream>
#include <array>
#include <vector>
#include <string> 
#include <cmath>
#include <fstream>
#include <stdexcept>
#include "planet.hpp"
#include "VecUtils.hpp"

using namespace VecUtils;

template<typename T>
void write_snapshots(std::vector<vec2<T>> snapshots, std::string filename)
{
    // Open the file and check for filesystem error
    std::fstream fileout;
    fileout.open(filename, std::fstream::out);
    if(!fileout)
    {
        throw std::runtime_error("File " + filename + " failed to open.");
    }

    // Loop over snapshot data and stream it to the file 
    for(auto &v : snapshots)
    {
        fileout << v[0] << " " << v[1] << "\n";
    }

    // good practice to close files when you're done
    // (will automatically close when fileout goes out of scope)
    fileout.close();
}

int main(int argc, char** argv)
{
    if(argc != 3)
    {
        return -1;
    }

    std::size_t steps;

    std::string integration_mode = "";
    for(int i = 1; i < argc; i++)
    {
        if(std::string(argv[i]) == "-i")
        {
            // if there is an argument following the flag then read it
            if(argc > (i+1))
            {
                integration_mode = argv[i+1];
                i++;
            }
            else
            {
                throw std::runtime_error("No argument provided for integrator (-i) option.");
            }
        }
        if(std::string(argv[i]) == "-t")
        {
            if(argc > (i+1))
            {
                steps = std::stol(argv[i+1]);
                i++;
                if(steps < 0)
                {
                    throw std::runtime_error("Number of timesteps must be positive.");
                }
            }
            else
            {
                throw std::runtime_error("No argument provided for integrator (-t) option.");
            }
        }
    }

    vec2<float> pos_star = {0,0};
    Planet<float> planet({2,0}, {0, 50});

    float mass_star = 100.0;

    float dt = 0.001;

    std::vector<vec2<float>> snapshots;

    for(std::size_t i = 0; i < steps; i++)
    {
        planet.update(pos_star, mass_star, dt);

       if(i%10 == 0) snapshots.push_back(planet.get_pos());
    }

    write_snapshots(snapshots, "output.txt");

    return 0; // return success!
}