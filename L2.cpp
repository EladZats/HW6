#include "L2.h"
    


l2_packet::l2_packet(const std::string& packet)
: data(extract_between_delimiters(packet, '|', 2 ,9))
{

    std::string src_txt = extract_between_delimiters(packet, '|', 0, 0);
    for (size_t i = 0; i < MAC_SIZE; i++){
        int end = (i == MAC_SIZE - 1) ? -1 : i;
        std::string part = extract_between_delimiters(src_txt, ':', i, end);
        src_mac[i] = std::stoul(part,nullptr,16);
    }
    std::string dst_txt = extract_between_delimiters(packet, '|', 1, 1);
    for (size_t i = 0; i < MAC_SIZE; i++){
        int end = (i == MAC_SIZE - 1) ? -1 : i;
        std::string part = extract_between_delimiters(dst_txt, ':', i, end);
        dst_mac[i] = std::stoul(part,nullptr,16);
    }

    cs = std::stoul(extract_between_delimiters(packet, '|', 10));
}

    bool l2_packet::validate_packet(open_port_vec open_ports,
                            uint8_t ip[IP_V4_SIZE],
                            uint8_t mask,
                            uint8_t mac[MAC_SIZE]){
        bool mac_valid = false;
        bool cs_correct = false;
        size_t counter = 0;
        for (size_t i = 0; i < MAC_SIZE; i++)
        {
            if (mac[i] == dst_mac[i]) counter++;
        }
        mac_valid = (counter == MAC_SIZE);
        
        if (byte_sum() == cs) cs_correct = true;

        if (mac_valid && cs_correct) return true;
        return false;
    }  

bool l2_packet::proccess_packet(open_port_vec &open_ports,
                            uint8_t ip[IP_V4_SIZE],
                            uint8_t mask,
                            memory_dest &dst){
    if (!data.validate_packet(open_ports,ip,mask,nullptr)) return false;
    if (!data.proccess_packet(open_ports,ip,mask,dst)) return false;
    return true;
}

                    

bool l2_packet::as_string(std::string &packet){
    return data.as_string(packet);

}


uint32_t l2_packet::byte_sum(){
    uint32_t sum = 0;

    for (int i = 0; i < MAC_SIZE; i++) {
        sum += src_mac[i];
    }

    for (int i = 0; i < MAC_SIZE; i++) {
        sum += dst_mac[i];
    }

    sum += data.byte_sum(false);

    return sum;
    
}