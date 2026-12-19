#include "L3.h"
    


l3_packet::l3_packet(const std::string& packet)
: data(extract_between_delimiters(packet, '|', 4))
{

    std::string src_txt = extract_between_delimiters(packet, '|', 0, 0);
    src_ip=0;
    for (size_t i = 0; i < IP_V4_SIZE; i++){
        int end = (i == IP_V4_SIZE - 1) ? -1 : i;
        std::string part = extract_between_delimiters(src_txt, '.', i, end);
        src_ip = (src_ip << 8) | std::stoul(part);
    }

    std::string dst_txt = extract_between_delimiters(packet, '|', 1, 1);
    dst_ip=0;
    for (size_t i = 0; i < IP_V4_SIZE; i++){
        int end = (i == IP_V4_SIZE - 1) ? -1 : i;
        std::string part = extract_between_delimiters(dst_txt, '.', i, end);
        dst_ip = (dst_ip << 8) | std::stoul(part);
    }

    ttl = std::stoul(extract_between_delimiters(packet, '|', 2, 2));
    cs = std::stoul(extract_between_delimiters(packet, '|', 3, 3));
    
}

    bool l3_packet::validate_packet(open_port_vec open_ports,
                            uint8_t ip[IP_V4_SIZE],
                            uint8_t mask,
                            uint8_t mac[MAC_SIZE]){
        bool ttl_valid = false;
        bool cs_correct = false;

        if (ttl > 0) ttl_valid = true;
        if (byte_sum(true) == cs) cs_correct = true;

        if (ttl_valid && cs_correct) return true;
        return false;
    }  

bool l3_packet::proccess_packet(open_port_vec &open_ports,
                            uint8_t ip[IP_V4_SIZE],
                            uint8_t mask,
                            memory_dest &dst){
    // check which case are we
    bool src_is_local = false;
    bool dst_is_local = false;
    bool dst_is_nic = false;
    uint32_t nic_ip = 0;
    for (size_t i = 0; i < IP_V4_SIZE; i++){
        nic_ip = (nic_ip << 8) | ip[i];
    }
    if (mask == 0) {
        src_is_local = true;
        dst_is_local = true;
    } else {
        src_is_local = (src_ip >> (32 - mask)) == (nic_ip >> (32 - mask));
        dst_is_local = (dst_ip >> (32 - mask)) == (nic_ip >> (32 - mask));
    }
    dst_is_nic = (dst_ip == nic_ip);
    // check finished - handles cases:

    if (dst_is_nic){                            //2.4
        if (!data.validate_packet(open_ports, ip, mask, nullptr)) return false;
        return data.proccess_packet(open_ports, ip, mask, dst);
    }
    if (dst_is_local){
        if (src_is_local){                       //2.5
            return false;
        }else{                                  // 2.1
            ttl--;
            if (ttl == 0) return false;
            cs = byte_sum(true);
            dst = RQ;
            return true;
        }
    }else{
        if (src_is_local){                      //2.2
            ttl--;
            if (ttl == 0) return false;
            src_ip=nic_ip;
            cs = byte_sum(true);
            dst = TQ;
            return true;
        }else{                                  // 2.3
            ttl--;
            if (ttl == 0) return false;
            cs = byte_sum(true);
            dst = TQ;
            return true;
        }
    }
    return false;
}

                    

bool l3_packet::as_string(std::string &packet){
    packet = "";
    for (int i = 3; i >= 0; i--) {
        packet += std::to_string((src_ip >> (i * 8)) & 0xff);
        if (i > 0) packet += ".";
    }
    packet += "|";

    for (int i = 3; i >= 0; i--) {
        packet += std::to_string((dst_ip >> (i * 8)) & 0xff);
        if (i > 0) packet += ".";
    }
    packet += "|";

    packet += std::to_string(ttl);
    packet += "|";
    packet += std::to_string(cs);
    packet += "|";

    std::string l4_string;
    if (!data.as_string(l4_string)) return false;
    packet += l4_string;

    return true;

}


uint32_t l3_packet::byte_sum(bool for_l3){
    uint32_t temp = src_ip;
    uint32_t sum = 0;

    for (int i = 0; i < 4; i++) {
        sum += temp & 0xff;
        temp = temp >> 8;
    }

    temp = dst_ip;
    for (int i = 0; i < 4; i++) {
        sum += temp & 0xff;
        temp = temp >> 8;
    }

    temp = ttl;
    for (int i = 0; i < 4; i++) {
        sum += temp & 0xff;
        temp = temp >> 8;
    }

    sum += data.byte_sum();

    if (!for_l3){
        temp = cs;
        for (int i = 0; i < 4; i++) {
            sum += temp & 0xff;
            temp = temp >> 8;
        }
    }
    return sum;
    
}