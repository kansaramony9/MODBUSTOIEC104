<?php

define('CRC16POLYN', 0xA001);

function decToHex($dec)
{

    $hex = base_convert($dec, 10, 16);
    //echo $hex;
    $len = (int) strlen($hex);
    if ($len == 4) {
        $h = substr($hex, 0, 2);
        $l = substr($hex, 2, 2);
    } else if ($len == 3) {
        $hex = '0' . $hex;
        $h = substr($hex, 0, 2);
        $l = substr($hex, 2, 2);

    } else if ($len == 2) {
        $hex = '00' . $hex;
        $h = '00';
        $l = substr($hex, 2, 2);

    } else if ($len == 1) {
//$hex='.$hex;
        $h = '00';
        $l = '0' . substr($hex, 0, 2);
    }

    return array($h, $l);
}
function crc16($data)
{
    $crc = 0xFFFF;
    for ($i = 0; $i < strlen($data); $i++) {
        $crc ^= ord($data[$i]);

        for ($j = 8; $j != 0; $j--) {
            if (($crc & 0x0001) != 0) {
                $crc >>= 1;
                $crc ^= 0xA001;
            } else {
                $crc >>= 1;
            }

        }
    }
    return $crc;
}

function CRC16Normal($buffer)
{
    $result = 0xFFFF;
    //echo $buffer;
    if (($length = strlen($buffer)) > 0) {
        for ($offset = 0; $offset < $length; $offset++) {
            $result ^= (ord($buffer[$offset]));
            for ($bitwise = 8; $bitwise != 0; $bitwise--) {
                if (($result & 0x0001)) {
                    $result >>= 1;
                    $result ^= CRC16POLYN;
                } else {
                    $result >>= 1;
                }
            }
        }
    }
    return $result;
}
/* Network */
function getIPv4Details()
{
    //1. cat /etc/network/interfaces | grep "iface eth" //returns all eth0 and eth1 alongwith static/dhcp status

    //2. ip addr | grep "scope global eth0" //returns detail about ip for eth0

    $ip = shell_exec("connmanctl services  |  cut -d '_' -f2 | tr -d '\n'");

    $a = "connmanctl services ethernet_";
    $b = $ip;
    $c = "_cable | grep \"IPv4 =\"";

    $ipv4Command = $a . $b . $c;
    //echo $d;
    $ipall = shell_exec($ipv4Command);
    $keyValPair = array();

    $t1 = explode('[', $ipall);
    $temp = explode(", ", preg_replace('/\]/i', "", $t1[1]));
    foreach ($temp as $val) {
        $keyValueArr = explode("=", $val);
        $keyValPair[trim($keyValueArr[0])] = $keyValueArr[1];

    }
    return $keyValPair;
}

// Converts hex to binary. Only one hex number at a time. Input format can be either X or XX. Returns in format: 00000000
function hextobin($hex)
{
    $hex = substr("00", 0, 2 - strlen($hex)) . $hex;
    $mybyte = decbin(hexdec($hex));
    $MyBitSec = substr("00000000", 0, 8 - strlen($mybyte)) . $mybyte;
    return $MyBitSec;
}

function getDNSDetails()
{
    $ip = shell_exec("connmanctl services  |  cut -d '_' -f2 | tr -d '\n'");
    $a1 = "connmanctl services ethernet_";
    $b1 = $ip;
    $c1 = "_cable | grep \"Nameservers =\"";
    $dnsConfigCommand = $a1 . $b1 . $c1;
    $ipnameserver = shell_exec($dnsConfigCommand);
    // print_r(preg_replace('\/= [/i', " ", explode('IPv4', $ipnameserver)[1]));
    $t1 = explode('[', $ipnameserver);
    $temp = explode(", ", preg_replace('/\]/i', "", $t1[1]));
    return $temp;
}
//*Note:- Uncomment all shell_exec when testing on actual device

function updateNetworkSummary()
{

    $result = "success";
    $ipMethod = $_POST['ip'];

    $out_ip = shell_exec("connmanctl services  |  cut -d '_' -f2 | tr -d '\n'");

    $a = "connmanctl config ethernet_";
    $b = $out_ip;

    //manual ip
    $c = "_cable --ipv4 manual ";

    // dhcp
    $f = "_cable --ipv4 dhcp";

    // nameserver dns
    $e = "_cable --nameservers ";
    if (strtolower($ipMethod) === "dhcp") {

        //dhcp ip string
        $updateIPv4Command = $a . $b . $f;

        $out = shell_exec($updateIPv4Command);
        if (!empty($out)) {
            $result = "fail";
        }

    } else {
        $ipaddress = $_POST['ipaddress'];
        $ipsubnetmask = $_POST['ipsubnetmask'];
        $defaultgateway = $_POST['defaultgateway'];
        $dns1 = $_POST['prednsaddress'];
        $dns2 = $_POST['altdnsaddress'];

        //dns nameserver
        $dnsUpdateCommand = $a . $b . $e . $dns1 . " " . $dns2;
        //manualIP command string

        $updateIPv4Command = $a . $b . $c . $ipaddress . " " . $ipsubnetmask . " " . $defaultgateway;

        $out1 = shell_exec($updateIPv4Command);

        $out2 = shell_exec($dnsUpdateCommand);
        if (!empty($out1) && !empty($out2)) {
            $result = "fail";
        }

    }
    return $result;

}

/* Network ends */
function rebootDevice()
{
    //*Note:- Uncomment all shell_exec when testing on actual device

    shell_exec("/sbin/reboot");

}
