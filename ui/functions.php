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

    return [$h, $l];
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
    $ip = shell_exec("connmanctl services  |  cut -d '_' -f2 | tr -d '\n'");

    $a = "connmanctl services ethernet_";
    $b = $ip;
    $c = "_cable | grep \"IPv4 =\"";

    $ipv4Command = $a . $b . $c;
    //echo $d;
    $ipall = shell_exec($ipv4Command);
    $keyValPair = array();

    $temp = explode(", ", preg_replace('/\]/i', "", explode('[', $ipall)[1]));
    foreach ($temp as $val) {
        $keyValueArr = explode("=", $val);
        $keyValPair[trim($keyValueArr[0])] = $keyValueArr[1];
    }
    return $keyValPair;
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
    $temp = explode(", ", preg_replace('/\]/i', "", explode('[', $ipnameserver)[1]));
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
/**
 * Calculates slope & b_yintercept
 */
function slopeAndIntercept($ymin, $ymax, $xmin, $xmax)
{
    try{

        $slope = ($ymax - $ymin) / ($xmax - $xmin);
        $b_yintercept = $ymin - ($slope * $xmin);
    }catch(DivisionByZeroError $e){
        $slope = 0;
        $b_yintercept = 0;
    }
    return array($slope, $b_yintercept);
}

/**
 * fetches ip port from post 
 */
function getIP_PortList()
{
    $ipPort = [];

    $totalIPs = $_POST['totalIPs'];
    for ($i = 1; $i <= $totalIPs; $i++) {
        if (isset($_POST["ip$i"]) && isset($_POST["port$i"])) {
            $ipPort[] = ["ip" => $_POST["ip$i"], "port" => $_POST["port$i"]];
        }
    }

    return $ipPort;
}
