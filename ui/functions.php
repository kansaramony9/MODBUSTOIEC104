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
    $slope = ($ymax - $ymin) / ($xmax - $xmin);
    $b_yintercept = $ymin - ($slope * $xmin);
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
