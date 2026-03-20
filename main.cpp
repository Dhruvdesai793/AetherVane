#include "PcapLiveDeviceList.h"
#include "Packet.h"
#include "EthLayer.h"
#include "IPv4Layer.h"
#include <iostream>
#include <vector>
#include <thread>
#include <chrono>

// thsi fn is called every time a packet arrives
static void onPacketArrives(pcpp::RawPacket* packet, pcpp::PcapLiveDevice* dev, void* cookie){
    // 1. parsing the raw bytes into a packet obj
    pcpp::Packet parsedPacket(packet);

    // 2. Checking if its ipv4
    if (parsedPacket.isPacketOfType(pcpp::IPv4)){
        // Extracting the IP layer
        auto* ipLayer = parsedPacket.getLayerOfType<pcpp::IPv4Layer>();

        // printing the source -> destination
        std::cout << "Packet: " << ipLayer->getSrcIPv4Address()
            << " -> " << ipLayer->getDstIPv4Address()
            << "[" << packet->getRawDataLen() << " bytes]" << std::endl;
                
    }

}

int main() {
    // 1. finding your interface (replacing "wlan0" with the actual name of prev interface)
    pcpp::PcapLiveDevice* dev = pcpp::PcapLiveDeviceList::getInstance().getPcapLiveDeviceByName("wlan0");

    if(dev == nullptr || !dev->open()){
        std::cerr << "Couldn't open device, try using sudo, maybe it will run" << std::endl;
        return 1;
    }

    std::cout << "sniffing on " << dev->getName() << "... Press ctrl+c to stop" << std::endl;

    // 2. starting the capture (async)
    dev->startCapture(onPacketArrives, NULL);

    // 3. keeping the main thread alive so the sniffer can work
    while(true){
    // Standard C++: "Hey thread, do nothing for 1 second"
    std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    return 0;
}