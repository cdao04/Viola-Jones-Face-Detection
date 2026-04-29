Viola-Jones Face Detection - Team 6 Project
Contributors: Christina Dao, Taegon Hibbitts, Parnika Murthy, Nuhad Samad

This directory contains the training module for the EFDS face detection system.

Workflow:
1. Load face and non-face training samples
2. Generate feature pool
3. Train weak classifiers using AdaBoost
4. Construct cascade stages
5. Save trained classifiers to configuration files


Main files:
- training_driver.cpp: program that runs full training pipeline
- adaboost.h/.cpp: implementws Adaboost to select weak classifiers
- classifier_cascade.h/.cpp: builds and evaluates them using a cascade of strong classifiers
- feature_gen.h/.cpp: generates Haar features and evaluates them using integral images
- data_selection.h/.cpp:loads and preprocesses training samples
- config.h/.cpp: writes and read classifier parameters to/from config files 


