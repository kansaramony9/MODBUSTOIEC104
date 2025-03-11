<?php
include_once "model/Modbus_str.php";
include_once "model/Card.php";
include_once "model/Map.php";
include_once "model/Modbusconfig_tcp.php";
include_once "model/Modbus_iec104_map.php";
include_once "model/Map_for_command.php";

require_once 'controller/db_connection.php';

class profileModel
{
    public $db;

    public $modbus_str;
    public $card;
    public $map;
    public $modbus_iec104_map;
    public $map_for_command;
    public $modbusconfig_tcp;

    public function __construct()
    {
        $this->modbus_str = new Modbus_str();
        $this->card = new Card();
        $this->map = new Map();
        $this->modbusconfig_tcp = new Modbusconfig_tcp();
        $this->modbus_iec104_map = new Modbus_iec104_map();
        $this->map_for_command = new Map_for_command();
        $this->db = new MyDB_IEC104();
    }

    public function getAllModbusFunctionTypes()
    {
        $ftype_id = array();
        $ftype = array();
        $q1 = "select * from function_type order by srno";
        $re1 = $this->db->query($q1);
        while ($r1 = $re1->fetchArray(SQLITE3_ASSOC)) {
            // array_push($ftype_id, $r1['srno']);
            // array_push($ftype, $r1['srno']);
            $ftype[$r1['srno']] = $r1['dtype'];
        }
        return $ftype;
    }

    public function getAllModbusDataFormat()
    {

        $did = array();
        $dtype = array();

        $qq = "select * from data_format order by srno";
        $re2 = $this->db->query($qq);
        while ($rr = $re2->fetchArray(SQLITE3_ASSOC)) {
            // array_push($did, $rr['srno']);
            // array_push($dtype, $rr['dtype']);
            $dtype[$rr['srno']] = $rr['dtype'];
        }
        return $dtype;
    }

    public function deleteModbusDevice($srno)
    {

        $r3 = $this->modbus_str->getDeviceInfo($srno);
        if ($r3['map'] != '0') {
            $status = $this->map->deleteMappingByRowId($r3['rowid']);
            // $status = $this->map->deleteMappingByMapId($r3['map']);
            $status = $this->modbus_iec104_map->deleteMappingByRowId($r3['rowid']);
        }

        $status = $this->modbus_str->delete($srno);
        return $status;
    }

    public function getAllASDUTypes()
    {
        $asduTypeList = array();
        $q5 = "select * from asdu ";
        $re7 = $this->db->query($q5);
        while ($r5 = $re7->fetchArray(SQLITE3_ASSOC)) {
            // array_push($slavetype, $r5['asdu_type']);
            // array_push($slaveid, $r5['asduid']);
            $asduTypeList[$r5['asduid']] = $r5['asdu_type'];
        }
        return $asduTypeList;
    }

    public function deleteIEC104SlaveDevice($rowid, $mapid)
    {

        $deviceSplit = explode("-", $rowid);
        if (strcmp($deviceSplit[0], "AI") != 0 && strcmp($deviceSplit[0], "DI") != 0) {
            $this->modbus_str->updateMap('0', $rowid);
            /* Delete all mappings from modbus_iec104_map */
            $this->modbus_iec104_map->deleteMappingByMapId($mapid);
        } else {
            $di_list = explode("|", $rowid);
            $this->card->updateMap('0', trim($di_list[0]));

            if (count($di_list) === 2) {
                $this->card->updateMap('0', trim($di_list[1]));
            }
        }
        $status = $this->map->deleteMappingByMapId($mapid);
        return $status;
    }
    
    public function deleteIEC104Command($rowid, $mapid)
    {
        $deviceSplit = explode("-", $rowid);
        if (strcmp($deviceSplit[0], "DO") != 0) {
            // $this->modbus_str->updateMap('0', $rowid);
            /* Modbus */
        } else {
            /* Digital Output */
            $do_list = explode("|", $rowid);
            $this->card->updateMap('0', trim($do_list[0]));

            if (count($do_list) === 2) {
                /* Second Digital Output resetting mapping*/
                $this->card->updateMap('0', trim($do_list[1]));
            }
        }
        $status = $this->map_for_command->deleteMappingByMapId($mapid);
        return $status;
    }

    /**
     * 
     * $mapid : The mapid whose mapping should be excluded from the given table id while fetching mapped object address list
     * $whoseMapid :  id of the table whose mapid if present in that table should be excluded.
     *  a. 1 for 'modbus_iec104_map' 
     *  b. 2 for 'map_for_command' 
     *  c. -1 for none (Default)
     * @return [] array of mapped objects
     */
    public function getAllMappedObjectAddress($mapid,$whoseMapid = -1)
    {
        $arr1 = $this->modbus_iec104_map->getObjectAddressList($whoseMapid === 1 ? $mapid : -1);
        $arr2 = $this->map_for_command->getCommandObjectAddressList($whoseMapid === 2 ? $mapid : -1);

        if(is_array($arr1) && is_array($arr2)){
            return sort(array_merge($arr1,$arr2)) ; 
        }else if(is_array($arr1)){
            return $arr1;
        }else if(is_array($arr2)){
            return $arr2;
        }

        return "False";
    }

    /**
     * Returns insert value string if no mapping found else returns false
     */
    public function getUnstructuredInsertMappingString($points,$rowid,$bitMasking,$doubleAsSingle,$modbusStartAddr,$asduTypeNo,$mapid = -2){
        $points = intval($points);
        $rowid = intval($rowid);
        $bitMasking = intval($bitMasking);
        $doubleAsSingle = intval($doubleAsSingle);
        $modbusStartAddr = intval($modbusStartAddr) - 1;
        $asduTypeNo = intval($asduTypeNo);
        $mapid = intval($mapid);

        $insertValueStr = "";
        $modbusBitList = [];
        $modbusAddrList = [];
        $objectAddrList = [];
        $modbusPoint1 = 'null';
        $modbusPoint2 = 'null';
        $objectAddr = 'null';
        $insertModbusAddr = 'null';
        $asduTypeNo = intval($asduTypeNo);

        /* Setting true if ASDU type is double point and not to be considered as single point */
        $isDoublePoint = $asduTypeNo >= 4 && $asduTypeNo<= 6 && $doubleAsSingle != 1 ? true : false;
        // if($isDoublePoint){
        //     $points = $points * 2;
        // }

        for ($i = 1; $i <= $points; $i++) { 
            
            /* Getting Modbus Address of given index*/
            $insertModbusAddr = $_POST["modbus_p0_$i"];
            // $insertModbusAddr = intVal($_POST["modbus_p0_$i"]);
            $objectAddr = $_POST["iec104_$i"];
            // $objectAddr = intVal($_POST["iec104_$i"]);

            array_push($objectAddrList,$objectAddr);
            

            if($bitMasking == 1){
                /* For BitMasking modbus address will be start address */
                $insertModbusAddr = $modbusStartAddr; 
                /* For BitMasking Getting bit no */
                $modbusPoint1 = $_POST["modbus_p0_$i"];

                $modbusBitList[] =  $modbusPoint1;

                // $modbusPoint1 = intVal($_POST["modbus_p0_$i"]);
            }else{
                $insertModbusAddr = intval($insertModbusAddr) - 1;
                /* for other asdu types than Single/Double Point inserting modbus address*/
                $modbusAddrList[] = $insertModbusAddr;
            }

            $insertValueStr.="(null,$rowid,$insertModbusAddr,$modbusPoint1,$mapid,$objectAddr) ,";

            /* asdu type is double point */
            if( $isDoublePoint ){
                // $i++;
                if($bitMasking == 1){
                    /* For BitMasking modbus address will be the start address so only getting second bit no*/
                    $modbusPoint2 = $_POST["modbus_p1_$i"];
                    // $modbusPoint2 = intVal($_POST["modbus_p1_$i"]);
                    
                    $modbusBitList[] =  $modbusPoint2;
                }else{
                    /* for other asdu types get second modbus address */
                    $insertModbusAddr = intval($_POST["modbus_p1_$i"] ) - 1;
                    // $insertModbusAddr = intVal($_POST["modbus_p1_$i"]);
                    $modbusAddrList[] = $insertModbusAddr;
                }
                $insertValueStr.="(null,$rowid,$insertModbusAddr,$modbusPoint2,$mapid,$objectAddr) ,";
            }
        
            $modbusPoint1 = 'null';
            $modbusPoint2 = 'null';
            $objectAddr = 'null';
            $insertModbusAddr = 'null';
        }

        if($bitMasking == 1){
            
            if( $this->modbus_iec104_map->checkBitMasking($rowid,$modbusStartAddr,$modbusBitList,$mapid)){
                return false;
            }
        }
        else{
            if($this->modbus_iec104_map->checkModbusAddress($rowid,$modbusAddrList,$mapid)){
                return false;
            }
        }

        if($this->modbus_iec104_map->checkObjectAddress($objectAddrList,$mapid)){
            return false;
        }

        if($this->map_for_command->checkObjectAddress($objectAddrList)){
            return false;
        }

        return rtrim($insertValueStr,",");
    }

    /**
     * Returns insert value string if no mapping found else returns false
     */
    public function getStructuredInsertMappingString($points,$rowid,$bitMasking,$doubleAsSingle,$bitStartNo,$modbusStartAddr,$asduTypeNo,$objectStartAddr,$mapid = -2){
        $points = intval($points);
        $rowid = intval($rowid);
        $bitMasking = intval($bitMasking);
        $bitStartNo = intval($bitStartNo);
        $doubleAsSingle = intval($doubleAsSingle);
        $modbusStartAddr = intval($modbusStartAddr) - 1;
        $asduTypeNo = intval($asduTypeNo);
        $objectStartAddr = intval($objectStartAddr);
        $mapid = intval($mapid);

        $modbusDetails = $this->modbus_str->getDeviceInfo($rowid);
        $modbusBitList = [];
        $modbusAddrList = [];
        $objectAddrList = [];
        $modbusPoint1 = 'null';
        $modbusPoint2 = 'null';
        $modbusTotalPoints = 'null';
        $insertModbusAddr = 'null';
        $insertValueStr = "";
        $asduTypeNo = intval($asduTypeNo);

        /* Setting true if ASDU type is double point and not to be considered as single point */
        $isDoublePoint = $asduTypeNo >= 4 && $asduTypeNo<= 6 && $doubleAsSingle != 1 ? true : false;

        $modbusTotalPoints = $points;
        if($isDoublePoint){
            $modbusTotalPoints = $points * 2;
        }

        if($bitMasking == 1){
            // $modbusBitList = $this->modbus_iec104_map->getUnmappedBitList($rowid,$modbusStartAddr);
            /* Generating bit array starting from provided bitstartno to value received by adding bitStartNo with no. of points */
            $modbusBitList = range($bitStartNo, $bitStartNo + $modbusTotalPoints - 1);

        }else{
            // $modbusAddrList = $this->modbus_iec104_map->getUnmappedModbusAddr($rowid);
            /* Generating modbus address array starting from provided modbus address till value received by adding modbus start address with no. of points */
            

            if($modbusDetails["data_format"] > 3){
                $listIndex = 0;
                foreach (range($modbusStartAddr,$modbusStartAddr + ($modbusTotalPoints * 2) - 1) as $modbusaddr1) {
                    if($listIndex % 2 == 0){

                        $modbusAddrList[] = $modbusaddr1;
                    }
                    $listIndex++;
                }
            }else{
                $modbusAddrList = range($modbusStartAddr,$modbusStartAddr + $modbusTotalPoints - 1);
            }
        }

        /* Generating object address array starting from provided object address till value received by adding object start address with no. of points */
        $objectAddrList = range($objectStartAddr,$objectStartAddr + $points - 1);


        // if(($bitMasking == 1 && count($modbusBitList) == 0) || count($modbusAddrList) == 0  || !$this->modbus_iec104_map->checkObjectAddress($objectAddrList)){
        if(($bitMasking == 1 && $this->modbus_iec104_map->checkBitMasking($rowid,$modbusStartAddr,$modbusBitList,$mapid)) || $this->modbus_iec104_map->checkModbusAddress($rowid,$modbusAddrList,$mapid) || $this->modbus_iec104_map->checkObjectAddress($objectAddrList,$mapid)){
            return false;
        }

        if($this->map_for_command->checkObjectAddress($objectAddrList)){
            return false;
        }

        for ($i = 0, $iec104Ctr = 0 ; $i < $modbusTotalPoints; $i++ , $iec104Ctr++) { 

            if($bitMasking == 1){
                /* For BitMasking modbus address will be same */
                $insertModbusAddr = $modbusStartAddr; 
                $modbusPoint1 = $modbusBitList[$i];
            }else{
                /* for other asdu types than Single/Double Point inserting modbus address*/
                $insertModbusAddr = $modbusAddrList[$i];
            }

            $objectAddr = $objectAddrList[$iec104Ctr];
            $insertValueStr.="(null,$rowid,$insertModbusAddr,$modbusPoint1,$mapid,$objectAddr) ,";

            
            /* asdu type is double point */
            if( $isDoublePoint ){
                $i++;

                if($bitMasking == 1){
                    /* For BitMasking modbus address will be the start address so only getting next bit no*/
                    $modbusPoint2 = $modbusBitList[$i];
                }else{
                    /* for other asdu types getting next modbus address */
                    $insertModbusAddr = $modbusAddrList[$i];
                }
                $insertValueStr.="(null,$rowid,$insertModbusAddr,$modbusPoint2,$mapid,$objectAddr) ,";
            }
           
            $modbusPoint1 = 'null';
            $modbusPoint2 = 'null';
            $objectAddr = 'null';
            $insertModbusAddr = 'null';
        }
        return rtrim($insertValueStr,",");
    }

    public function checkCmdMapping($mapid,$rowid,$ip,$asduType,$objAddr,$modbusP1,$modbusP2)
    {
        $asduType = intval($asduType);
        // $rowid = intval($rowid);
        $objAddr = intval($objAddr);
        $modbusP1 = intval($modbusP1);
        $modbusP2 = intval($modbusP2);
        // $modbusAddrList = [$modbusP1,$modbusP2];
     

        $isDoubleCommand = $asduType == 22 || $asduType== 23 ? true : false;

        
        if($this->modbus_iec104_map->checkObjectAddress([$objAddr],-1) || $this->map_for_command->checkObjectAddress([$objAddr], $mapid) || $this->map_for_command->checkForRelay($ip, $modbusP1, $modbusP2, $mapid)){
        // if($this->map_for_command->checkModbusAddress($rowid,$modbusAddrList,$mapid) || $this->modbus_iec104_map->checkObjectAddress([$objAddr],-1) || $this->map_for_command->checkObjectAddress($objAddr, $mapid)){
            return false;
        }

        return true;
    }
    
}
