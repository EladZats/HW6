CXX = g++
CXXFLAGS = -g -Wall -std=c++11
CCLINK = g++
RM = rm -f

nic_sim.exe : main.cpp NIC_sim.cpp L2.cpp L3.cpp L4.cpp 
	$(CCLINK) $(CXXFLAGS) main.cpp NIC_sim.cpp L2.cpp L3.cpp L4.cpp -o nic_sim.exe


clean:
	$(RM) nic_sim.exe