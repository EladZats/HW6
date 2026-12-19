#include "L4.h"
    
    
    
l4_packet::l4_packet(const std::string& packet){
    src_port = std::stoul(extract_between_delimiters(packet, '|', 0, 0));
    dst_port = std::stoul(extract_between_delimiters(packet, '|', 1, 1));
    addr = std::stoul(extract_between_delimiters(packet, '|', 2, 2));
    std::string data_text = extract_between_delimiters(packet, '|', 3);
    for (size_t i = 0; i < PACKET_DATA_SIZE; i++)
    {
        int end = (i == PACKET_DATA_SIZE - 1) ? -1 : i;
        data[i]= std::stoul(extract_between_delimiters
        (data_text, ' ', i,end),nullptr,16);
    }
    


    
}

    bool l4_packet::validate_packet(open_port_vec open_ports,
                            uint8_t ip[IP_V4_SIZE],
                            uint8_t mask,
                            uint8_t mac[MAC_SIZE]){
        bool has_port_connection = false;
        bool addr_valid = false;
        for (size_t i = 0; i < open_ports.size(); i++) {
            uint16_t checked_dst= open_ports[i].dst_prt;
            uint16_t checked_src= open_ports[i].src_prt;

            if (checked_dst==dst_port && checked_src==src_port){
                has_port_connection = true;
            }
        }
        if(addr <=(DATA_ARR_SIZE-PACKET_DATA_SIZE)){
            addr_valid =true;
        }

        if (addr_valid && has_port_connection) return true;

        return false;
    }  

bool l4_packet::proccess_packet(open_port_vec &open_ports,
                            uint8_t ip[IP_V4_SIZE],
                            uint8_t mask,
                            memory_dest &dst){
    size_t port_num;
    bool has_port_connection = false;   
    if (addr > DATA_ARR_SIZE - PACKET_DATA_SIZE) return false;                         
    for (size_t i = 0; i < open_ports.size(); i++) {
        uint16_t checked_dst= open_ports[i].dst_prt;
        uint16_t checked_src= open_ports[i].src_prt;

        if (checked_dst==dst_port && checked_src==src_port){
            port_num = i;
            has_port_connection = true;
        }
        
    }
    if (!has_port_connection) return false;
    for (size_t i = 0; i < PACKET_DATA_SIZE ; i++)
    {
        open_ports[port_num].data[addr+i] = data[i];
    }
    dst = LOCAL_DRAM;
    return true;
}

                    

bool l4_packet::as_string(std::string &packet){
    const char hex[] = "0123456789abcdef";
    packet = std::to_string (src_port);
    packet += "|";
    packet += std::to_string(dst_port);
    packet += "|";
    packet += std::to_string(addr);
    packet += "|";
    for (size_t i = 0; i < PACKET_DATA_SIZE; i++)
    {
        
        packet += hex[data[i] / 16];
        packet += hex[data[i] % 16];
        if (i<PACKET_DATA_SIZE -1)packet += " "; 
    }
    return true;

}

uint32_t l4_packet::byte_sum(){
    uint16_t temp16 = src_port;
    uint32_t sum = 0;

        for (int i = 0; i < 2; i++) {
            sum += temp16 & 0xff;
            temp16 = temp16 >> 8;
        }

        temp16 = dst_port;
        for (int i = 0; i < 2; i++) {
            sum += temp16 & 0xff;
            temp16 = temp16 >> 8;
        }
        uint32_t temp32 = addr;
        for (int i = 0; i < 4; i++) {
            sum += temp32 & 0xff;
            temp32 = temp32 >> 8;
        }
        for (int i = 0; i < PACKET_DATA_SIZE; i++) {
            sum += data[i];
        }
        return sum;

}