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
    //
    // auto eth1
    // iface eth1 inet static
    //         address 172.16.16.103
    //         netmask 255.255.255.0
    //         gateway 172.16.16.1

    $out = shell_exec('cat /etc/network/interfaces | grep "iface eth"');
    $out = explode("\n", $out);
    $networkInterfaces = array();

    //getting all values from /etc/network/interfaces
    if (count($out) > 0) {
        foreach ($out as $line) {
            if (!empty($line)) {

                $line = explode(" ", $line);
                $ethName = trim($line[1]);

                $ipdetails = explode("\n", shell_exec("awk '/iface " . $ethName . "/{x=NR+3;next}(NR<=x){print}' /etc/network/interfaces"));

                $temp = array();
                $temp["name"] = $ethName;
                $temp["status"] = trim($line[3]);

                foreach ($ipdetails as $details) {
                    if (!empty($details)) {
                        $details = explode(" ", trim($details));
                        $temp[trim($details[0])] = trim($details[1]);
                    }
                }
                array_push($networkInterfaces, $temp);
            }
        }

    }

    //old code
    // $out = shell_exec('cat /etc/network/interfaces | grep "iface eth"');
    // $out = explode("\n", $out);
    // $networkInterfaces = array();
    // if (count($out) != 0) {
    //     foreach ($out as $line) {
    //         if (!empty($line)) {
    //             $line = explode(" ", $line);
    //             array_push($networkInterfaces, array("name" => $line[1], "status" => $line[3]));
    //         }
    //     }
    // }

    // $networkInterfaces = array_map(function ($device) {
    //     //$out = shell_exec(" netstat -rn | awk '/".$device["name"]."/{print $0}' | head -n 1");
    //     $out = explode("/", shell_exec('ip add | grep "scope global ' . $device["name"] . '" | awk \'{print $2}\'')); //returns ip for specific ethernet at column 2 so using '$2'
    //     $device["ip"] = $out[0];
    //     return $device;
    // }, $networkInterfaces);

    if (empty($networkInterfaces)) {
        return "fail";
    }
    return array("ethernet0" => $networkInterfaces[0], "ethernet1" => $networkInterfaces[1]);
}

// Converts hex to binary. Only one hex number at a time. Input format can be either X or XX. Returns in format: 00000000
function hextobin($hex)
{
    $data = "";
    $len = strlen($hex);
    for ($i = 0; $i < $len; $i += 2) {
        $data .= chr(hexdec(substr($hex, $i, 2)));
    }
    return $data;
}
function getDNSDetails()
{
    $out = shell_exec("sed -n '1,4p' /etc/resolv.conf");

    $dns = array();
    if (empty($out)) {
        return "fail";
    }

    $out = explode("\n", $out);
    foreach ($out as $line) {
        if (!empty($line)) {
            $line = explode(" ", $line);
            array_push($dns, trim($line[1]));
        }
    }

    return $dns;
}
//*Note:- Uncomment all shell_exec when testing on actual device

function updateNetworkSummary()
{

    //to update network summary for ps100
    //"sed -i '/eth0/!b;n;n;c\ \ \ \ \ \ \ \ address 192.168.100.111' /etc/network/interfaces" here
    // | /eth0/ is matching pattern |n for next line | c for replacing entire line | '\ ' for entering space before text i.e. address
    $result = "success";

    $ipMethod = strtolower($_POST['status']);
    $ethernetName = $_POST['ethernetName'];

    $out = shell_exec("sed -i '/" . $ethernetName . "/!b;n;ciface " . $ethernetName . " inet " . $ipMethod . "' /etc/network/interfaces");

    if (!empty($out)) {
        return "fail";
    }
    if (strtolower($ipMethod) === "dhcp") {

        //dhcp ip string
        // $updateIPv4Command = $a . $b . $f;

        // $out = shell_exec($updateIPv4Command);
        // if (!empty($out)) {
        //     $result = "fail";
        // }

    } else {

        $currentDirectory = getcwd() . "/";
        $limit = 0;

        //creating files when resolv.txt is not present
        if (!file_exists($currentDirectory . "resolv.txt")) {
            shell_exec("touch resolv.txt");
            $startLine = 0;
        } else {
            $totalLines = explode(" ", shell_exec("wc -l resolv.txt"));
            $startLine = $totalLines[0];
        }
        //inserting temporary data in resolv.txt to easily change dns
        for ($i = $startLine; $i < 4; $i++) {

            shell_exec("echo nameserver 0.0.0.0 >> resolv.txt");

        }

        $ipaddress = $_POST['ipaddress'];
        $ipsubnetmask = $_POST['ipsubnetmask'];
        $defaultgateway = $_POST['defaultgateway'];
        $dns1 = $_POST['prednsaddress'];
        $dns2 = $_POST['altdnsaddress'];

        //updating ip address
        $out1 = shell_exec(" sed -i '/" . $ethernetName . "/!b;n;n;c\ \ \ \ \ \ \ \ address " . $ipaddress . "' /etc/network/interfaces");

        //updating ip subnet mask
        $out2 = shell_exec(" sed -i '/" . $ethernetName . "/!b;n;n;n;c\ \ \ \ \ \ \ \ netmask " . $ipsubnetmask . "' /etc/network/interfaces");

        //updating ip gateway
        $out3 = shell_exec(" sed -i '/" . $ethernetName . "/!b;n;n;n;n;c\ \ \ \ \ \ \ \ gateway " . $defaultgateway . "' /etc/network/interfaces");

        //updating dns
        if (trim($ethernetName) === "eth0") {

            //for eth0 updating dns for 1st two lines
            //here 1p is matching if 1st line in resolv.txt is empty or not , if empty then append (between '&&' and '||') else just replace (after '||')
            // $out4 = shell_exec('[ -z "`sed -n \'1p\' resolv.txt`" ] && echo \'nameserver ' . $dns1 . '\' >> resolv.txt || sed -i \'1 c\\nameserver ' . $dns1 . '\' resolv.txt');
            // $out4 = shell_exec('[ -z "`sed -n \'2p\' resolv.txt`" ] && echo \'nameserver ' . $dns2 . '\' >> resolv.txt || sed -i \'2 c\\nameserver ' . $dns2 . '\' resolv.txt');
            shell_exec('sed -i \'1 c\\nameserver ' . $dns1 . '\' resolv.txt');
            shell_exec('sed -i \'2 c\\nameserver ' . $dns2 . '\' resolv.txt');

        } else {

            //for eth1 updating dns for 3rd and 4th line
            // $out4 = shell_exec('[ -z "`sed -n \'3p\' resolv.txt`" ] && echo \'nameserver ' . $dns1 . '\' >> resolv.txt || sed -i \'3 c\\nameserver ' . $dns1 . '\' resolv.txt');
            // $out4 = shell_exec('[ -z "`sed -n \'4p\' resolv.txt`" ] && echo \'nameserver ' . $dns2 . '\' >> resolv.txt || sed -i \'4 c\\nameserver ' . $dns2 . '\' resolv.txt');
            shell_exec('sed -i \'3 c\\nameserver ' . $dns1 . '\' resolv.txt');
            shell_exec('sed -i \'4 c\\nameserver ' . $dns2 . '\' resolv.txt');
        }

        //executing shell script file to reflect in original resolve config(dns) file
        shell_exec("/www/pages/iec104/dns");
        if (!empty($out1) && !empty($out2) && !empty($out3)) {
            $result = "fail";
        }

        if (!empty($out1) && !empty($out2) && !empty($out3)) {
            $result = "fail";
        }
        //resetting network settings
        shell_exec("/etc/init.d/networking restart");

    }
    return $result;

}

/* Network ends */
function rebootDevice()
{
    //*Note:- Uncomment all shell_exec when testing on actual device

    shell_exec("/sbin/reboot");

}
