#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <cmath>
#include <random>
#include <chrono>

typedef std::size_t HASH_INDEX_T;

struct MyStringHash {
    HASH_INDEX_T rValues[5] { 983132572, 1468777056, 552714139, 984953261, 261934300 };
    MyStringHash(bool debug = true)
    {
        if(false == debug){
            generateRValues();
        }
    }
    // hash function entry point (i.e. this is h(k))
    HASH_INDEX_T operator()(const std::string& k) const
    {
        // Add your code here
        unsigned long long parts[5] = {0}; //use this for very large numbers, init to 0 
        int end = static_cast<int>(k.size()); //stores end for current part
        int partIndex = 4; //to fill from back

        while(end > 0 && partIndex >= 0) { //go through from right to left (up to 6 char)
            int start = end - 6; 
            if (start < 0) start = 0; 
            //convert from base (36) to unsigned long long, use value = value * 36 + digit 
            unsigned long long value = 0; 
            for (int i = start; i < end; i++) {
                value = value * 36 + static_cast<unsigned long long>(letterDigitToNumber(k[i]));
            }
            parts[partIndex] = value; //store 
            partIndex--; //move to next
            end = start; //update
        }
        //now for h(k)
        unsigned long long h = 0;
        for (int i = 0; i < 5; i++) {
            //need to cast to ULL so mult done in 64-bit 
            h += static_cast<unsigned long long>(rValues[i]) * parts[i]; 
        }
        return static_cast<HASH_INDEX_T>(h);
    }

    // A likely helper function is to convert a-z,0-9 to an integral value 0-35
    HASH_INDEX_T letterDigitToNumber(char letter) const
    {
        // Add code here or delete this helper function if you do not want it
        //convert from upper case to lower case 
        if (letter >= 'A' && letter <= 'Z') {
            letter = static_cast<char>(letter - 'A' + 'a');
        }
        //letters a=0, b=1 etc
        if (letter >= 'a' && letter <= 'z') {
            return static_cast<HASH_INDEX_T>(letter - 'a');
        }
        //now 0=26, 1=27 etc
        return static_cast<HASH_INDEX_T>(letter - '0') + 26;
    }

    // Code to generate the random R values
    void generateRValues()
    {
        // obtain a seed from the system clock:
        unsigned seed = std::chrono::system_clock::now().time_since_epoch().count();
        std::mt19937 generator (seed);  // mt19937 is a standard random number generator

        // Simply call generator() [it has an operator()] to get another random number
        for(int i{ 0 }; i < 5; ++i)
        {
            rValues[i] = generator();
        }
    }
};

#endif
