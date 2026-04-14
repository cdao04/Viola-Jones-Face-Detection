#ifndef CONFIG_H
#define CONFIG_H

#include "adaboost.h"
#include <stdio.h>
#include <iostream>
/*

    formatting of the StrongClassifier into a plaintext configuration file
    each EFDS classifier actor reads one during the configure mode
    filename convention: classifier_[index].cfg

    file format:

    feature type    <type>
    x               <x>
    y               <y>
    w               <w>
    h               <h>
    threshold       <t>
    polarity        <p>
    weight          <w>

    the interface between the training module and the EFDS
*/

/* write_config()

    writes one config file as needed for a classifier

    inputs:
        wc              : weak classifier to format to
        index           : classifier's position in cascade chain
        directory       : path to write the config file to

    returns:
        0 on success, -1 on error
*/

int write_config(const std::vector<WeakClassifier>& wc, int index, const char* directory);

/* read_config()

    parses a config file back to a WeakClassifier 
    
    inputs:
        config_path     : path to config file

    output:
        wc              : weak classifier

    returns:
        0 on success, -1 on error
*/

int read_config(const char* config_path, std::vector<WeakClassifier>& wc);

#endif

