/**
 * @file NIC_sim.hpp
 * @brief This header defines the NIC simulator class, responsible for managing
 *        NIC parameters, processing packets, and storing simulation results.
 *
 * The purpose of this class is to simulate the behavior of a Network Interface
 * Card by updating configurations, handling packet flows, and outputting the 
 * final state of memory and queues.
 */


#ifndef __NIC_SIM__
#define __NIC_SIM__

#include "common.hpp"
#include "packets.hpp"
#include "L2.h"
#include "L3.h"
#include "L4.h"

class nic_sim {
    public:
    /**
     * @fn nic_sim
     * @brief Constructor of the class.
     * 
     * @param param_file - File name containing the NIC's parameters.
     *
     * @return New simulation object.
     */
    nic_sim(std::string param_file);

    /**
     * @fn nic_flow
     * @brief Process and store to relevant location all packets in packet_file.
     *
     * @param packet_file - Name of file containing packets as strings.
     *
     * @return None.
     */
    void nic_flow(std::string packet_file);

    /**
     * @fn nic_print_results
     * @brief Prints all data stored in memory to stdout in the following format:
     *
     *        LOCAL DRAM:
     *        [src] [dst]: [data - DATA_ARR_SIZE bytes]
     *        [src] [dst]: [data - DATA_ARR_SIZE bytes]
     *        ...
     *
     *        RQ:
     *        [each packet in separate line]
     *
     *        TQ:
     *        [each packet in separate line]
     *
     * @return None.
     */
    void nic_print_results();

    /**
     * @fn ~nic_sim
     * @brief Destructor of the class.
     *
     * @return None.
     */
    ~nic_sim();

    private:
    /**
     * @fn packet_factory
     * @brief Gets a string representing a packet, creates the corresponding
     *        packet type, and returns a pointer to a generic_packet.
     *
     * @param packet - String representation of a packet.
     *
     * @return Pointer to a generic_packet object.
     */
    generic_packet *packet_factory(std::string &packet);

    /**
     * @param open_ports - Vector containing all open communications.
     * @param RQ - Vector of strings to store packets that sent to RQ.
     * @param TQ - Vector of strings to store packets that sent to TQ.
     */
    common::open_port_vec open_ports;
    std::vector<std::string> RQ;
    std::vector<std::string> TQ;
    uint8_t mac[MAC_SIZE];
    uint8_t ip[IP_V4_SIZE];
    uint8_t mask;

    /**
     * @note It is recommended and even encouraged to add new functions or
     *       additional parameters to the object, but the existing functionality
     *       must be implemented.
     */

static std::string extract_between_delimiters(const std::string& input,
                                        char delimiter,
                                        int start_index,
                                        int end_index = -1)
    {
        std::vector<size_t> positions;
        size_t pos = input.find(delimiter);
        size_t start = 0;

        /* Create position vector. */
        while (pos != std::string::npos) {
            positions.push_back(pos);
            pos = input.find(delimiter, pos + 1);
        }

        /* Check start index. */
        if (start_index < 0 || start_index > static_cast<int>(positions.size())) {
            return "";
        }

        if (start_index > 0) {
            if (start_index > positions.size()) return ""; // invalid
            start = positions[start_index - 1] + 1;
        }

        /* Extract everything after start delimiter to end of string. */
        if (end_index == -1) {
            return input.substr(start);
        }

        /* Validate end_index. */
        if (end_index < start_index || end_index >= static_cast<int>(positions.size())) {
            return "";
        }

        size_t len = positions[end_index] - start;

        return input.substr(start, len);
    }
};

#endif