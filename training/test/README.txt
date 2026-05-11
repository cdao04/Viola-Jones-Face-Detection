This is a testing suite for various configurations of the training module.
test01 and test02 are tests of basic features such as loading a sample
and the creation/evaluation of a weak classifier. The other tests perform 
runs of the training module configured with different M values, and 
return a diagnostic of their performance as well as configuration files
to be used in the full EFDS graph.

*IMPORTANT*: Do not run "dxtest" in the base "test" directory, and only run
"dxtest" in the first two numbered tests (test01, test02). The tests of the
full training module were not designed to be run more than one time, and 
some configurations take several hours to finish running.
