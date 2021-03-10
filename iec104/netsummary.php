<?php
$str1 = "00142da2974f  IPv4 = [ Method=dhcp, Address=172.16.16.201, Netmask=255.255.255.0, Gateway=172.16.16.1 ]";
$str2 = "  Nameservers = [ 8.8.8.8, 8.8.4.4, 4.2.2.2 ]";

function getIPv4Details($str)
{
    $keyValPair = array();
    $t1 = explode('[', $str);
    $str = preg_replace('/\]/i', "", $t1[1]);
    $temp = explode(", ", $str);
    foreach ($temp as $val) {
        $keyValueArr = explode("=", $val);
        $keyValPair[trim($keyValueArr[0])] = $keyValueArr[1];

    }
    return $keyValPair;
}
function getDNSDetails($str)
{
    $t1 = explode('[', $str);
    $str = preg_replace('/\]/i', "", $t1[1]);
    $temp = explode(", ", $str);
    return $temp;

}
