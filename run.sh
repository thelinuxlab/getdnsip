sudo apt install binutils
sudo apt install build-essential
sudo apt install vim

clear

echo "++++++++++Compiling gethostip source code++++++++++++"
echo "++++++Please Wait for the compiling to finish+++++++++"
gcc ./gethostIP.c -o gethostip
echo "+++++ Done +++++"
echo "++++ You can run the gethostip ++++"
echo "++++ Type: ./gethostip  To run the gethostip program+++++"
