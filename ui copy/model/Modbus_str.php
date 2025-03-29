<?php
require_once 'controller/db_connection.php';

class modbus_str
{
    public $db;
    public function __construct()
    {
        $this->db = new MyDB_IEC104();
    }
    public function getAllModbusDevice()
    {
        $q4 = "SELECT m_str.* FROM modbus_str m_str ORDER BY m_str.rowid";
        $re4 = $this->db->query($q4);
        $deviceList = array();

        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {
            $ipPortList = [];
            $q5 = "SELECT * FROM modbusconfig_tcp WHERE rowid = '" . $r4['rowid'] . "'";
            $re5 = $this->db->query($q5);
            while ($r5 = $re5->fetchArray(SQLITE3_ASSOC)) {
                $ipPortList[] = ["ip" => $r5['ip'], "port" => $r5['port']];
                $r4 = array_merge($r4, ["ipPortList" => $ipPortList]);
            }
            $deviceList[$r4['rowid']] = $r4;
        }

        return $deviceList;
    }
    public function getAllModbusDevice1()
    {
        $q4 = "SELECT m_str.*,m_tcp.ip,m_tcp.port FROM modbus_str m_str LEFT OUTER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid ORDER BY m_str.rowid";
        $re4 = $this->db->query($q4);
        $deviceList = array();
        while ($r4 = $re4->fetchArray(SQLITE3_ASSOC)) {

            $deviceList[$r4['rowid']] = $r4;
        }
        return $deviceList;
    }

    public function getModbusUnmappedDeviceList()
    {
        $slave_add = array();
        $q3 = "select * from modbus_str";
        // $q3 = "select * from modbus_str where map='0' ";
        $re3 = $this->db->query($q3);
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            $rowid = intval($r3['rowid']);
            $addr = intval($r3['sadd']) - 1;
            $points = intval($r3['len']);

            if($r3['data_format'] == 3){
                $mappedAddrList = $this->getMappedModbusAddressByRowId($rowid,true);
                $allAddrList = range($addr, ($addr + $points - 1));
            }else{
                /* For data format except unsigned int 16 */
                $mappedAddrList = $this->getMappedModbusAddressByRowId($rowid);

                if($r3['data_format'] <= 2){
                    $step = 1;
                }else{
                    $step = 2;
                }
                $allAddrList = ($points == 1 && $r3['data_format'] <= 2) || ($points == 2 && $r3['data_format'] > 3) ? [$addr] : range($addr, ($addr + $points - 1), $step);
            }

            $unmappedAddrList = array_diff($allAddrList,$mappedAddrList);
            if(count($unmappedAddrList) != 0){
                array_push($slave_add, $r3['rowid'] . "-" . $r3['description']);
            }

        }
        

        return $slave_add;
    }


     public function getModbusIEC104Cmd_UnmappedList()
    {
        $slave_add = array();
        /* Getting only coil registers . Holding register will be added in future versions*/
        $q3 = "select * from modbus_str m_str WHERE m_str.fun = 1 OR m_str.fun = 2";
        // $q3 = "select * from modbus_str where map='0' ";
        $re3 = $this->db->query($q3);
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            $rowid = intval($r3['rowid']);
            $addr = intval($r3['sadd']) - 1;
            $points = intval($r3['len']);

            $mappedAddrList = $this->getCmdMappedModbusAddrByRowId($rowid);
            $allAddrList = $points == 1 ? [$addr] : range($addr, ($addr + $points - 1), 1);

            $unmappedAddrList = array_diff($allAddrList,$mappedAddrList);
            if(count($unmappedAddrList) != 0){
                array_push($slave_add, $r3['rowid'] . "-" . $r3['description']);
            }

        }
        

        return $slave_add;
    }

    public function getMappedModbusAddressByRowId($rowid,$considerBitCount = false){
        
        $mappedAddrList = array();

        $q3 = "SELECT DISTINCT(modbus_addr) AS modbus_addr, COUNT(bit_no) AS total_bits from modbus_iec104_map where rowid = '$rowid' GROUP BY modbus_addr HAVING COUNT(bit_no) = 16 OR COUNT(bit_no) = 0";
        // $q3 = "SELECT DISTINCT(modbus_addr) AS modbus_addr, COUNT(bit_no) AS total_bits from modbus_iec104_map where rowid = '$rowid' and (bit_no IS NULL or (bit_no IN (0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15)))  GROUP BY modbus_addr HAVING COUNT(bit_no) = 16";
        $re3 = $this->db->query($q3);
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            if(!$considerBitCount || ($considerBitCount && ($r3["total_bits"] == 16 || $r3["total_bits"] == 0))){
                $mappedAddrList[] = intval($r3["modbus_addr"]);
            }
            // $mappedAddrList[] = intval($r3["modbus_addr"]);
        }
        return $mappedAddrList;

    }

    public function getCmdMappedModbusAddrByRowId($rowid,$mapid = -1){
        
        $mappedAddrList = array();

        $q3 = "SELECT  operate_p1 AS modbus_addr1, operate_p2 AS modbus_addr2 from map_for_command where device 
        = '$rowid' AND mapid != '$mapid'";
        $re3 = $this->db->query($q3);
        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            $mappedAddrList[] = intval($r3["modbus_addr1"]);
            if($r3["modbus_addr2"] !== 'null'){
                $mappedAddrList[] = intval($r3["modbus_addr2"]);
            }
        }
        return $mappedAddrList;

    }
    public function getDeviceInfo($rowid)
    {
        $getMapQuery = "select * from modbus_str where rowid='" . $rowid . "'";
        $getMapInfo = $this->db->query($getMapQuery);
        $r3 = $getMapInfo->fetchArray(SQLITE3_ASSOC);
        
        return $r3;
    }
    public function delete($rowId)
    {
        $del = "delete from modbus_str where rowid='" . $rowId . "' ";
        $red = $this->db->exec($del);
        if (empty($this->getAllModbusDevice())) {
            $this->resetAutoIncrement();
        }
        if (!$red) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }
    }
    public function updateMap($mapVal, $rowid)
    {
        $up = "update modbus_str set map='$mapVal' where rowid='" . $rowid . "'";
        $rreup = $this->db->exec($up);
        if (!$rreup) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            //echo $this->db->changes(), "updated successfully\n";
            return "success";
        }
    }

    public function updateDevice($deviceDetails)
    {

        $q1 = "Update modbus_str set `sid`='" . $deviceDetails["sid"] . "',`sid_hex`='" . $deviceDetails["sid_hex"] . "',`fun`='" . $deviceDetails["fun"] . "',`data_format`='" . $deviceDetails["data_format"] . "',`sadd`='" . $deviceDetails["sadd"] . "',`sadd_H`='" . $deviceDetails["sadd_H"] . "',`sadd_L`='" . $deviceDetails["sadd_L"] . "',`points`='" . $deviceDetails["points"] . "',`len`='" . $deviceDetails["len"] . "',`description`='" . $deviceDetails["description"] . "',`lower_limit`='" . $deviceDetails["lower_limit"] . "',`upper_limit`='" . $deviceDetails["upper_limit"] . "',`crc`='" . $deviceDetails["crc"] . "',`crc_H`='" . $deviceDetails["crc_H"] . "', `crc_L`='" . $deviceDetails["crc_L"] . "',`connection_type`='" . $deviceDetails["connection_type"] . "'  where rowid='" . $deviceDetails["rowid"] . "'";

        $re = $this->db->exec($q1);
        if (!$re) {
            echo $this->db->lastErrorMsg();
            return "fail";
        } else {
            return "success";
            //echo $db->changes(), "updated successfully\n";
        }
    }
    public function insertDevice($newDeviceDetails)
    {

        $q1 = "Insert into modbus_str (`sid`,`sid_hex`,`fun`,`data_format`,`sadd`,`sadd_H`,`sadd_L`,`len`,`points`,`description`,`lower_limit`,`upper_limit`,`map`,`crc`,`crc_H`,`crc_L`,`connection_type`)
        values ('" . $newDeviceDetails["sid"] . "','" . $newDeviceDetails["sid_hex"] . "','" . $newDeviceDetails["fun"] . "','" . $newDeviceDetails["data_format"] . "','" . $newDeviceDetails["sadd"] . "','" . $newDeviceDetails["sadd_H"] . "','" . $newDeviceDetails["sadd_L"] . "','" . $newDeviceDetails["len"] . "','" . $newDeviceDetails["points"] . "','" . $newDeviceDetails["description"] . "','" . $newDeviceDetails["lower_limit"] . "','" . $newDeviceDetails["upper_limit"] . "','0','" . $newDeviceDetails["crc"] . "','" . $newDeviceDetails["crc_H"] . "','" . $newDeviceDetails["crc_L"] . "','" . $newDeviceDetails["connection_type"] . "')";

        $re1 = $this->db->exec($q1);
        if (!$re1) {
            echo $this->db->lastErrorMsg();
            return "Fail";
        } else {
            //echo $db->changes(), "updated successfully\n";
            return $this->db->lastInsertRowID();
            // return "success";
        }
    }
    public function resetAutoIncrement()
    {
        $q1 = "UPDATE `sqlite_sequence` SET `seq` = 0 WHERE `name` = 'modbus_str'";
        $re1 = $this->db->exec($q1);
    }

    public function isAddressAvailable($slaveId, $searchAddr,$searchPoints, $connectionType,$ftype, $ip = null, $rowId = null)
    {

        $searchAddr = intval($searchAddr);
        $slave_add = array();

        if ($connectionType === 3) {
            /* For TCP */
            $q3 = "SELECT m_str.*,m_tcp.ip,m_tcp.port FROM modbus_str m_str LEFT OUTER JOIN modbusconfig_tcp m_tcp ON m_str.rowid = m_tcp.rowid WHERE m_str.sid='$slaveId' AND m_str.fun='$ftype' AND m_str.connection_type='$connectionType' AND m_str.rowid!='$rowId' AND m_tcp.ip='$ip'";
        } else {
            /* For Serial */
            $q3 = "SELECT * FROM modbus_str WHERE rowid!='$rowId' AND sid='$slaveId' AND fun='$ftype' AND connection_type='$connectionType'";
        }




        $re3 = $this->db->query($q3);

        while ($r3 = $re3->fetchArray(SQLITE3_ASSOC)) {
            $startAdd = intval($r3['sadd']);
            $regCount = intval($r3['len']) - 1;
            // echo "$startAdd , $regCount";

            $addrArr = range($startAdd, $startAdd + $regCount);
            $searchEndAddress = $searchAddr + $searchPoints - 1;
            // echo "\n" . print_r($addrArr, true);
            $searchArrRange = range($searchAddr,$searchEndAddress);
            $elementsPresent = array_diff($searchArrRange,$addrArr);
            if (count($elementsPresent) != $searchPoints) {
            // if (in_array($searchAddr, $addrArr) ||in_array($searchEndAddress, $addrArr) ) {
                return true;
            }
        }
        return false;
    }
}
