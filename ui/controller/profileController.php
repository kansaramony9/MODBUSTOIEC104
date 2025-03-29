<?php
include_once "model/profileModel.php";
include_once "model/Connection_type.php";
include_once "functions.php";

class profileController
{
    public $pModel;
    public $connection_typeList;

    public $mdbus_DeviceList;
    public $mdbus_functionTypeList;
    public $mdbus_dataFormatList;
    public $mdbus_unmappedDeviceList;
    public $mdbus_iec104_command_unmapped;

    public $aidi_unmappedList;
    public $aidi_List;
    public $do_unmappedList;
    public $do_List;

    public $asdu_typeList;
    public $iec104_mappedList;
    public $iec104_command_mappedList;

    public function __construct()
    {
        $this->connection_typeList = (new Connection_type())->getAll();

        $this->pModel = new profileModel();

        $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
        $this->mdbus_functionTypeList = $this->pModel->getAllModbusFunctionTypes();
        $this->mdbus_dataFormatList = $this->pModel->getAllModbusDataFormat();
        $this->mdbus_unmappedDeviceList = $this->pModel->modbus_str->getModbusUnmappedDeviceList();

        $this->aidi_unmappedList = $this->pModel->card->getAIDIUnmappedList();
        $this->aidi_List = $this->pModel->card->getAllAIDIList();
        $this->do_unmappedList = $this->pModel->card->getDOUnmappedList();
        $this->do_List = $this->pModel->card->getAllDOList();

        $this->asdu_typeList = $this->pModel->getAllASDUTypes();
        $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
        $this->iec104_command_mappedList = $this->pModel->map_for_command->getAllMappedList();
        
    }

    public function getAllUnmappedDeviceList()
    {
        $this->aidi_unmappedList = $this->pModel->card->getAIDIUnmappedList();
        $this->mdbus_unmappedDeviceList = $this->pModel->modbus_str->getModbusUnmappedDeviceList();
        return array_merge($this->aidi_unmappedList, $this->mdbus_unmappedDeviceList);
    }

    public function getAllCmdUnmappedDeviceList()
    {
        // $this->do_unmappedList  = ["DO-1"]; //testing remove it
        // $this->mdbus_iec104_command_unmapped = $this->pModel->modbus_str->getModbusIEC104Cmd_UnmappedList(); //testing remove it
        $this->do_unmappedList  = $this->pModel->card->getDOUnmappedList();
        // $this->mdbus_iec104_command_unmapped = $this->pModel->modbus_str->getModbusIEC104Cmd_UnmappedList();
        // return array_merge($this->do_unmappedList, $this->mdbus_iec104_command_unmapped);
        return array_merge($this->do_unmappedList);
    }
    public function render()
    {
        if (isset($_POST['delete'])) {
            $srno = $_POST['sr'];

            $this->pModel->deleteModbusDevice($srno);
            // header('Location:profile.php');

        }

        if (isset($_POST['delete1'])) {
            $mapid = $_POST['sr1'];
            $rowid = $_POST['sr2'];
            $this->pModel->deleteIEC104SlaveDevice($rowid, $mapid);
            // header('Location:profile.php');

        }
    }
    public function renderModbusDeviceList()
    {
        // $this->mdbus_functionTypeList = $this->pModel->getAllModbusFunctionTypes();
        // $this->mdbus_dataFormatList = $this->pModel->getAllModbusDataFormat();
        //$tblView = "";
        // $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
        // $this->mdbus_unmappedDeviceList = $this->pModel->modbus_str->getModbusUnmappedDeviceList();
        $deviceList = $this->mdbus_DeviceList;
        $functionTypeList = $this->mdbus_functionTypeList;
        $dataFormatList = $this->mdbus_dataFormatList;
        $connectionType = $this->connection_typeList;

        include 'view/modbusDeviceView.php';
        return $tblView;
    }

    public function renderAIDIList()
    {
        // $this->aidi_unmappedList = $this->pModel->card->getAIDIUnmappedList();
        // $this->aidi_List = $this->pModel->card->getAllAIDIList();
        // $tblView = "";
        $aidi_List = $this->aidi_List;
        include 'view/aidiListView.php';
        return $tblView;
    }

    public function renderiec104SlaveMappingList()
    {
        // $this->asdu_typeList = $this->pModel->getAllASDUTypes();
        // $this->iec104_mappedList = $this->pModel->map->getAllMappedList();

        // $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
        // $this->mdbus_unmappedDeviceList = $this->pModel->modbus_str->getModbusUnmappedDeviceList();
        $asdu_types = $this->asdu_typeList;
        $iec104MappedDeviceList = $this->iec104_mappedList;

        // $tblView = "";
        include 'view/iec104SlaveDeviceView.php';
        return $tblView;
    }

    public function renderiec104SlaveCmdMappingList()
    {
        // $this->asdu_typeList = $this->pModel->getAllASDUTypes();
        // $this->iec104_mappedList = $this->pModel->map->getAllMappedList();

        // $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
        // $this->mdbus_unmappedDeviceList = $this->pModel->modbus_str->getModbusUnmappedDeviceList();
        $asdu_types = $this->asdu_typeList;
        $iec104CmdMappedDeviceList = $this->iec104_command_mappedList;

        // $tblView = "";
        include 'view/iec104SlaveCmdDeviceView.php';
        return $tblView;
    }

    public function updateModbusDevice()
    {

        $rowid = $_POST['rowid'];
        $sadd = $_POST['esadd'];
        $point = $_POST['epoint'];
        $ftype = $_POST['eftype'];
        $desc = $_POST['edesc'];
        $dtype = $_POST['edtype'];
        $startadd = $_POST['estartadd'] - 1;
        $startadd_row = $_POST['estartadd']; //for data - visualization

        $llimit = $_POST['ellimit'];

        $ulimit = $_POST['eulimit'];

        $connection_type = intval($_POST['connection_type']);
        $ipPortList = null;

        $totalReg = $point;

        if ($dtype > 3) {
            $totalReg = $point * 2;
        }
        // for tcp 
        if ($connection_type == 2) {
            $ipPortList = getIP_PortList();

            foreach ($ipPortList as $ipPort) {
                if ($this->pModel->modbus_str->isAddressAvailable($sadd, $startadd_row,$totalReg, $connection_type,$ftype, $ipPort['ip'], $rowid)) {
                    return "Address '$startadd_row' already present for ip '" . $ipPort['ip'] . "'.";
                }
            }
        } else if ($this->pModel->modbus_str->isAddressAvailable($sadd, $startadd_row,$totalReg, $connection_type,$ftype, null, $rowid)) {
            return "Address '$startadd_row' already present";
        }


        // $shex = dechex($startadd);
        $hh = decToHex($startadd);

     
        $phex = dechex($totalReg);
        if ((strlen($phex) == 2) || (strlen($phex) == 1)) {
            $x21 = '00';
        } else {
            $x21 = '0';
        }
        if (strlen($phex) == 1) {
            $x55 = '0' . $phex;
        } else {
            $x55 = $phex;
        }

        $phex = dechex($sadd);
        if ($sadd <= 0xf) {
            $xsadd = '0' . $phex;
        } else {
            $xsadd = $phex;
        }

        $xftype = '0' . $ftype;

        // define('CRC16POLYN', 0xA001);

        $x = $xsadd;
        $x1 = $xftype;
        $x2 = $hh[0];
        $x3 = $hh[1];
        $x4 = $x21;
        $x5 = $x55;
        $rawquery = "$x$x1$x2$x3$x4$x5";
        $crcHexArr = decToHex(CRC16Normal(hex2bin($rawquery)));
        // $crcHexArr = str_split($crc, 2);
        $switch = $crcHexArr[1] . $crcHexArr[0];
        $crcDec = hexdec($switch);
        $hexArray = decToHex($startadd);
        $deviceDetails = array(
            "rowid" => $rowid, "sid" => $sadd, "sid_hex" => $xsadd, "fun" => $ftype, "data_format" => $dtype, "sadd" => $startadd_row, "sadd_H" => $hexArray[0], "sadd_L" => $hexArray[1],
            "points" => $point, "len" => $totalReg, "description" => $desc, "lower_limit" => $llimit, "upper_limit" => $ulimit, "crc" => $crcDec, "crc_H" => $crcHexArr[1], "crc_L" => $crcHexArr[0],
            "connection_type" => $connection_type
        );

        $status = $this->pModel->modbus_str->updateDevice($deviceDetails);


        // if ($status === "success") {
        //     $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
        // }

        //checks if row is present then deletes it
        if ($this->pModel->modbusconfig_tcp->isRowPresent($rowid)) {
            $status = $this->pModel->modbusconfig_tcp->delete($rowid);
        }
        if ($status === "success") {
            // if (intval($connection_type) == 2) {
            //     $newModbusTCPDetails = array("rowid" => $rowid, "ip" => $ip, "port" => $port);
            //     $status = $this->pModel->modbusconfig_tcp->insertModbusConnection($newModbusTCPDetails);
            // }
            if (intval($connection_type) == 2) {
                foreach ($ipPortList as $ipPort) {
                    $newModbusTCPDetails = array("rowid" => $rowid, "ip" => $ipPort["ip"], "port" => $ipPort["port"]);
                    $status = $this->pModel->modbusconfig_tcp->insertModbusConnection($newModbusTCPDetails);
                }
            }
            $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();

            $mapid = $this->mdbus_DeviceList[(int)$rowid]["map"];

            //updating b_yintercept and slope
            if ($mapid != 0) {
                $ymin = $this->iec104_mappedList[$mapid]["lower_limit"];
                $ymax = $this->iec104_mappedList[$mapid]["upper_limit"];

                [$slope, $b_yintercept] = slopeAndIntercept($ymin, $ymax, $llimit, $ulimit);
                $scalingDetails = ["mapid" => $mapid, "b_yintercept" => $b_yintercept, "slope" => $slope];
                $this->pModel->map->updateScalingValues($scalingDetails);
            }
        }

        return $status;
    }

    public function addModbusDevice()
    {

        $sadd = $_POST['sadd'];
        $desc = $_POST['desc'];
        $ftype = $_POST['ftype'];
        $dtype = $_POST['dtype'];
        $point = $_POST['point'];
        $startadd = $_POST['startadd'] - 1;
        $startadd_row = $_POST['startadd'];
        $llimit = $_POST['llimit'];
        $ulimit = $_POST['ulimit'];
        $connection_type = intval($_POST['connection_type']);
        $ipPortList = null;

        $totalReg = $point;
        if ($dtype > 3) {
            $totalReg = $point * 2;
        }

        // for tcp 
        if ($connection_type == 2) {
            $ipPortList = getIP_PortList();

            foreach ($ipPortList as $ipPort) {
                if ($this->pModel->modbus_str->isAddressAvailable($sadd, $startadd_row, $totalReg,$connection_type,$ftype, $ipPort['ip'])) {
                    return "Address '$startadd_row' already present for ip '" . $ipPort['ip'] . "'.";
                }
            }
        } else if ($this->pModel->modbus_str->isAddressAvailable($sadd, $startadd_row,$totalReg, $connection_type,$ftype)) {
            return "Address '$startadd_row' already present";
        }


        $hh = decToHex($startadd);

       

        $phex = dechex($totalReg);
        if ((strlen($phex) == 2) || (strlen($phex) == 1)) {
            $x21 = '00';
        } else {
            $x21 = '0';
        }

        if (strlen($phex) == 1) {
            $x55 = '0' . $phex;
        } else {
            $x55 = $phex;
        }

        $phex = dechex($sadd);
        if ($sadd <= 0xf) {
            $xsadd = '0' . $phex;
        } else {
            $xsadd = $phex;
        }

        $xftype = '0' . $ftype;

        // define('CRC16POLYN', 0xA001);
        $x = $xsadd;
        $x1 = $xftype;
        $x2 = $hh[0];
        $x3 = $hh[1];
        $x4 = $x21;
        $x5 = $x55;
        $rawquery = "$x$x1$x2$x3$x4$x5";
        $crcHex = decToHex(CRC16Normal(hex2bin($rawquery)));
        // $crcHex = str_split($crc, 2);
        $switch = $crcHex[1] . $crcHex[0];
        $crcDec = hexdec($switch);
        $hexArray = decToHex($startadd);

        //check if ip exists


        // if ($connection_type == 2 && $this->pModel->modbusconfig_tcp->isIPExists($ip)) {
        //     return "IP '$ip' is already present";
        // }


        $deviceDetails = array(
            "sid" => $sadd, "sid_hex" => $xsadd, "fun" => $ftype, "data_format" => $dtype, "sadd" => $startadd_row, "sadd_H" => $hexArray[0], "sadd_L" => $hexArray[1],
            "points" => $point, "len" => $totalReg, "description" => $desc, "lower_limit" => $llimit, "upper_limit" => $ulimit, "crc" => $crcDec, "crc_H" => $crcHex[1], "crc_L" => $crcHex[0],
            "connection_type" => $connection_type
        );



        $status = $this->pModel->modbus_str->insertDevice($deviceDetails); //returns row id if successfully inserted

        if ($status !== "Fail") {
            $rowId = $status;
            if (intval($connection_type) == 2) {
                foreach ($ipPortList as $ipPort) {
                    $newModbusTCPDetails = array("rowid" => $rowId, "ip" => $ipPort["ip"], "port" => $ipPort["port"]);

                    $status = $this->pModel->modbusconfig_tcp->insertModbusConnection($newModbusTCPDetails);
                }
            }
            $status = "success";

            $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
        }
        return $status;
    }

    public function deleteModbusDevice()
    {
        $rowid = $_POST['rowid'];

        $status = $this->pModel->deleteModbusDevice($rowid);
        if ($status === "success") {
            $this->pModel->modbusconfig_tcp->delete($rowid);
            $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
            $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
            $this->iec104_command_mappedList = $this->pModel->map->getAllMappedList();

        }
        return $status;
    }

    public function updateAIDI()
    {

        $rowid = $_POST['erowid'];
        $channel = $_POST['echannel'];
        $type = $_POST['etype'];
        $description = $_POST['edescription'];
        $lower_limit = $_POST['ellimit'];
        $upper_limit = $_POST['eulimit'];

        $aidiDetails = array("rowid" => $rowid, "type" => $type, "description" => $description, "channel" => $channel, "lower_limit" => $lower_limit, "upper_limit" => $upper_limit);

        $status = $this->pModel->card->updateAIDIDetails($aidiDetails);
        if ($status === "success") {
            $this->aidi_List = $this->pModel->card->getAllAIDIList();
        }
        return $status;
    }

    public function updateAIDI_GPIO()
    {

        $rowid = $_POST['rowid'];
        $channel = $_POST['channel'];
        $gpio_no = $_POST['gpio_no'];

        $aidiDetails = array("rowid" => $rowid, "channel" => $channel, "gpio_no" => $gpio_no);

        $status = $this->pModel->card->updateGPIO($aidiDetails);

        if ($status === "success") {
            $this->aidi_List = $this->pModel->card->getAllAIDIList();
        }
        return $status;
    }

    public function addMappingDetails()
    {
        
        $insertValuesStr = "";
        $device = $_POST['objslavedevice'];
        $desc = $_POST['objslavedesc'];
        $bitMasking = $_POST['bitMasking'];
        $doubleAsSingle = $_POST['singleAsDoubleCheck'];
        $asduType = intval($_POST['objslavetype']);
        $secondDIInput = $_POST['objdoubleType'];
        $address_type = intval($_POST['objslaveaddtype']);
        $modbusStartAddress = intval($_POST['modbusAddress']);
        $modbusStartBitNo = intval($_POST['modbusStartBitNo']);
        $obj = intval($_POST['objadd']);
        $point = intval($_POST['objpoint']);
        $commonASDU = intval($_POST['objCommonASDU']);
        $lower = intval($_POST['objlower']);
        $upper = intval($_POST['objupper']);
        $group = intval($_POST['objgroup']);
        $periodic = $_POST['objperiodic'];
        $percentage = $_POST['objpercentage'];
        // $short = $_POST['objshort'];
        // $long = $_POST['objlong'];
        $event_log = $_POST['event_log'];
        $currentTime = date("Y-m-d H:i:s");
        $mapid = end($this->iec104_mappedList) ? end($this->iec104_mappedList)["mapid"] : 0;
        $mapid = $mapid + 1;

        $deviceSplit = explode("-", $device);

      
        $deviceLower = 0;
        $deviceUpper = 0;
        $slope = 0;
        $b_yintercept = 0;
        


        if (strcmp($deviceSplit[0], "AI") != 0 && strcmp($deviceSplit[0], "DI") != 0) {
            /** Gettinginput values str i.e. (null,'<rowid>','<modbus_addr>','<bit_no>','<mapid>','<object_address>'),...) 
             * OR false if modbus address is already mapped for given rowid
             * OR false bit_no is already present 
             * OR false Object address is already
             * */
            if( $address_type == 0){
                /* Unstructured Address type getting mapping insert string */
                $insertValuesStr = $this->pModel->getUnstructuredInsertMappingString($point,$device,$bitMasking,$doubleAsSingle,$modbusStartAddress,$asduType,$mapid);
            }else{
                /* Structured Address type getting mapping insert string */
                $insertValuesStr = $this->pModel->getStructuredInsertMappingString($point,$device,$bitMasking,$doubleAsSingle,$modbusStartBitNo,$modbusStartAddress,$asduType,$obj,$mapid);
                
            }
            if(!$insertValuesStr){
                return "Address '$obj' already present";
            }

            $this->pModel->modbus_str->updateMap($mapid, $device);
            $mdbusDevice = $this->mdbus_DeviceList[(int)$device];
            $deviceLower = $mdbusDevice["lower_limit"];
            $deviceUpper = $mdbusDevice["upper_limit"];

            /* Calculation slope and b_yintercept from ymin-max & xmin-max */
            [$slope, $b_yintercept] = slopeAndIntercept($lower, $upper, $deviceLower, $deviceUpper);
        } else {

            //checks for object address available or not
            if ($this->pModel->map->isAddressAvailable($obj) ) {
                // echo "Address '$obj' already present";
                return "Address '$obj' already present";
            }
            //for Analog input fetching lower and upper limit for slope and yintercept calculation
            if (strcmp($deviceSplit[0], "AI") == 0) {
                $aidiDevice = $this->pModel->card->getAIDIDeviceByChannel($device);
                $deviceLower = floatval($aidiDevice["lower_limit"]);
                $deviceUpper = floatval($aidiDevice["upper_limit"]);

                /* Calculation slope and b_yintercept from ymin-max & xmin-max */
                [$slope, $b_yintercept] = slopeAndIntercept($lower, $upper, $deviceLower, $deviceUpper);
            }

            $this->pModel->card->updateMap($mapid, $device);

            if (!empty($secondDIInput)) {
                $device = $device . " | " . $secondDIInput;

                $this->pModel->card->updateMap($mapid, $secondDIInput);
            }
        }

        $mapDetails = array(
            "mapid" => $mapid, "device" => $device, "description" => $desc, "bit_masking" => $bitMasking, "double_as_single" => $doubleAsSingle, "slave_type" => $asduType, "address_type" => $address_type, "object_address" => $obj,
            "points" => $point,"common_asdu" => $commonASDU, "lower_limit" => $lower, "upper_limit" => $upper, "group_id" => $group, "periodic_level" => $periodic, "percentage" => $percentage, /*"short_time" => $short, "long_time" => $long,*/ "updateon" => $currentTime, "b_yintercept" => $b_yintercept, "slope" => $slope, "event_log" => $event_log
        );

        $status = $this->pModel->map->addMappingDetails($mapDetails);

        if ($status === "success") {
            if (strcmp($deviceSplit[0], "AI") != 0 && strcmp($deviceSplit[0], "DI") != 0) {
                /* If mapped device is modbus then adding mapping of created insert string to modbus_iec104_map */
                if($insertValuesStr){
                    $this->pModel->modbus_iec104_map->addMappingDetails($insertValuesStr);
                }
            }
            $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
        }
        return $status;
    }

    public function updateMappingDetails()
    {

        $insertValuesStr = "";

        $mapid = intval($_POST['mapid']);
        $device = $_POST['eslavedevice'];
        $bitMasking = $_POST['bitMasking'];
        $doubleAsSingle = $_POST['singleAsDoubleCheck'];
        $description = $_POST['eslavedesc'];
        $asduType = intval($_POST['eslavetype']);
        $secondDIInput = $_POST['edoubleType'];
        $address_type = $_POST['eslaveadd'];
        $modbusStartAddress = intval($_POST['modbusAddress']);
        $modbusStartBitNo = intval($_POST['modbusStartBitNo']);
        $obj = intval($_POST['eobjectadd']);
        $point = intval($_POST['enopoints']);
        $commonASDU = intval($_POST['eCommonASDU']);
        $lower = intval($_POST['elower']);
        $upper = intval($_POST['eupper']);
        $group = $_POST['egroup'];
        $periodic = $_POST['eperiodic'];
        $percentage = $_POST['epercentage'];
        // $short = $_POST['eshort'];
        // $long = $_POST['elong'];
        $event_log = $_POST['event_log'];
        $currentTime = date("Y-m-d H:i:s");

        $deviceSplit = explode("-", $device);

        $deviceLower = 0;
        $deviceUpper = 0;
        $slope = 0;
        $b_yintercept = 0;
        

        //checks for object address available or not
        // if ($this->pModel->map->isAddressAvailable($obj, $mapid)) {
        //     // echo "Address '$obj' already present";
        //     return "Address '$obj' already present";
        // }

        if (strcmp($deviceSplit[0], "AI") != 0 && strcmp($deviceSplit[0], "DI") != 0) {
            /** Gettinginput values str i.e. (null,'<rowid>','<modbus_addr>','<bit_no>','<mapid>','<object_address>'),...) 
             * OR false if modbus address is already mapped for given rowid
             * OR false bit_no is already present 
             * OR false Object address is already
             * */
            if( $address_type == 0){
                /* Unstructured Address type getting mapping insert string */
                $insertValuesStr = $this->pModel->getUnstructuredInsertMappingString($point,$device,$bitMasking,$doubleAsSingle,$modbusStartAddress,$asduType,$mapid);
            }else{
                /* Structured Address type getting mapping insert string */
                $insertValuesStr = $this->pModel->getStructuredInsertMappingString($point,$device,$bitMasking,$doubleAsSingle,$modbusStartBitNo,$modbusStartAddress,$asduType,$obj,$mapid);
                
            }

            if(!$insertValuesStr){
                return "Address '$obj' already present";
            }
            $this->pModel->modbus_str->updateMap($mapid, $device);
            $mdbusDevice = $this->mdbus_DeviceList[(int)$device];
            $deviceLower = $mdbusDevice["lower_limit"];
            $deviceUpper = $mdbusDevice["upper_limit"];

             /* Calculation slope and b_yintercept from ymin-max & xmin-max */
             [$slope, $b_yintercept] = slopeAndIntercept($lower, $upper, $deviceLower, $deviceUpper);
        } else {
             //checks for object address available or not
             if ($this->pModel->map->isAddressAvailable($obj, $mapid) ) {
                // echo "Address '$obj' already present";
                return "Address '$obj' already present";
            }

            //for Analog input fetching lower and upper limit for slope and yintercept calculation
            if (strcmp($deviceSplit[0], "AI") == 0) {
                $aidiDevice = $this->pModel->card->getAIDIDeviceByChannel($device);
                $deviceLower = floatval($aidiDevice["lower_limit"]);
                $deviceUpper = floatval($aidiDevice["upper_limit"]);

                 /* Calculation slope and b_yintercept from ymin-max & xmin-max */
                 [$slope, $b_yintercept] = slopeAndIntercept($lower, $upper, $deviceLower, $deviceUpper);
            }

            $this->pModel->card->updateMap($mapid, $device);
            if (!empty($secondDIInput)) {
                $device = $device . " | " . $secondDIInput;
                $this->pModel->card->updateMap($mapid, $secondDIInput);
            }
        }


       
        $mapDetails = array(
            "mapid" => $mapid, "device" => $device, "description" => $description,"bit_masking" => $bitMasking, "double_as_single" => $doubleAsSingle, "slave_type" => $asduType, "address_type" => $address_type, "object_address" => $obj,
            "points" => $point, "common_asdu"=> $commonASDU,"lower_limit" => $lower, "upper_limit" => $upper, "group_id" => $group, "periodic_level" => $periodic, "percentage" => $percentage, /*"short_time" => $short, "long_time" => $long,*/ "updateon" => $currentTime, "b_yintercept" => $b_yintercept, "slope" => $slope, "event_log" => $event_log
        );

        $status = $this->pModel->map->updateMappingDetails($mapDetails);
        
        if ($status === "success") {
            /* If mapped device is modbus then adding mapping of created insert string to modbus_iec104_map */
            if (strcmp($deviceSplit[0], "AI") != 0 && strcmp($deviceSplit[0], "DI") != 0) {
                /* Deleting all mapping */
                $status = $this->pModel->modbus_iec104_map->deleteMappingByMapId($mapid);
    
                /* Adding mapping again into modbus_iec104_map */
                if($status === "success" && $insertValuesStr){
                    $this->pModel->modbus_iec104_map->addMappingDetails($insertValuesStr);
                }

            }
            $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
        }
        return $status;
    }

    public function deleteMapping()
    {
        $mapid = $_POST['mapid'];
        $device = $_POST['device'];

        $status = $this->pModel->deleteIEC104SlaveDevice($device, $mapid);

        if ($status === "success") {
            $this->mdbus_DeviceList = $this->pModel->modbus_str->getAllModbusDevice();
            $this->iec104_mappedList = $this->pModel->map->getAllMappedList();
            $this->mdbus_unmappedDeviceList = $this->pModel->modbus_str->getModbusUnmappedDeviceList();
            $this->aidi_unmappedList = $this->pModel->card->getAIDIUnmappedList();
        }
        return $status;
    }

    #region Command Map
    public function addMappingDetailsCmd(){

        $device = $_POST['objslavedeviceCmd'];
        $desc = $_POST['objslavedescCmd'];
        $asduType = intval($_POST['objslavetypeCmd']);
        $secondDIInput = $_POST['objdoubleTypeCmd'];
        $modbusP1 = intval($_POST['modbusp1Cmd']) - 1;
        $modbusP2 = $_POST['modbusp2Cmd'] === "" ? -1 : intval($_POST['modbusp2Cmd']) - 1;
        $objAddr = intval($_POST['objaddCmd']);
        $commonASDU = intval($_POST['objCommonASDUCmd']);
        $short = $_POST['objshortpulseCmd'];
        $long = $_POST['objlongpulseCmd'];
        $selectBeforeExecute = $_POST['objselectexecuteCmd'];
        $operateP1 = "null";
        $operateP2 = "null";
        $deviceSplit = explode("-", $device);

        $isDoubleCommand = $asduType == 22 || $asduType == 23 ? true : false;
        $point = $isDoubleCommand ? 2 : 1;
        $currentTime = date("Y-m-d H:i:s");

        $mapid = end($this->iec104_command_mappedList) ? end($this->iec104_command_mappedList)["mapid"] : 0;
        $mapid = $mapid + 1;

        if (strcmp($deviceSplit[0], "DO") == 0) {
            /* Digital Output */
            if ($this->pModel->modbus_iec104_map->checkObjectAddress([$objAddr], -1) || $this->pModel->map_for_command->checkObjectAddress($objAddr, -1)) {
                return "Address '$objAddr' already present";
            }
            /* Updating mapping for 1st DO */
            $this->pModel->card->updateMap($mapid, $device);

            $operateP1 = $device;
            if ($isDoubleCommand && !empty($secondDIInput)) {
                $device = $device . " | " . $secondDIInput;

                /* Updating mapping for 2nd DO */
                $this->pModel->card->updateMap($mapid, $secondDIInput);
                $operateP2 = $secondDIInput;
            }
        }else{
            /* Modbus Address */

            if(!$this->pModel->checkCmdMapping($mapid,$device,$asduType,$objAddr,$modbusP1,$modbusP2)){
                return "fail";
            }

            $operateP1 = $modbusP1;
            if($isDoubleCommand){
                $operateP2 = $modbusP2;
            }
        }

        $mapDetails = array(
            "mapid" => $mapid, "device" => $device, "description" => $desc,  "slave_type" => $asduType,"object_address" => $objAddr,
            "points" => $point,"common_asdu" => $commonASDU, "short_pulse" => $short, "long_pulse" => $long, "select_before_execute" => $selectBeforeExecute, "operate_p1" => $operateP1,"operate_p2" => $operateP2,"updateon" => $currentTime
        );

        $status = $this->pModel->map_for_command->add($mapDetails);

        if ($status === "success") {
            $this->iec104_command_mappedList = $this->pModel->map_for_command->getAllMappedList();
        }
        return $status;


    }

    public function updateMappingDetailsCmd(){

        $mapid = $_POST['mapid_cmd'];

        $device = $_POST['eslavedeviceCmd'];
        $desc = $_POST['eslavedescCmd'];
        $asduType = intval($_POST['eslavetypeCmd']);
        // $secondDIInput = $_POST['edoubleTypeCmd'];
        $modbusP1 = intval($_POST['modbusp1Cmd']) - 1;
        $modbusP2 = $_POST['modbusp2Cmd'] === "" ? -1 : intval($_POST['modbusp2Cmd']) - 1;
        $objAddr = intval($_POST['eobjaddCmd']);
        $commonASDU = intval($_POST['eCommonASDUCmd']);
        $short = $_POST['eshortpulseCmd'];
        $long = $_POST['elongpulseCmd'];
        $selectBeforeExecute = $_POST['eselectexecuteCmd'];
        $operateP1 = "null";
        $operateP2 = "null";
        $deviceSplit = explode("-", $device);

        $isDoubleCommand = $asduType == 22 || $asduType == 23 ? true : false;
        $point = $isDoubleCommand ? 2 : 1;
        $currentTime = date("Y-m-d H:i:s");

        if (strcmp($deviceSplit[0], "DO") == 0) {
            /* Digital Output */
            if ($this->pModel->modbus_iec104_map->checkObjectAddress([$objAddr], -1) || $this->pModel->map_for_command->checkObjectAddress($objAddr,$mapid)) {
                return "Address '$objAddr' already present";
            }
            
            $operateP1 = $device;
            if ($isDoubleCommand && !empty($secondDIInput)) {
                $device = $device . " | " . $secondDIInput;

                /* Updating mapping for 2nd DO */
                $this->pModel->card->updateMap($mapid, $secondDIInput);
                $operateP2 = $secondDIInput;
            }

        }else{
            /* Modbus */

            if(!$this->pModel->checkCmdMapping($mapid,$device,$asduType,$objAddr,$modbusP1,$modbusP2)){
                return "fail";
            }


            $operateP1 = $modbusP1;
            if($isDoubleCommand){
                $operateP2 = $modbusP2;
            }
        }
        

        $mapDetails = array(
            "mapid" => $mapid, "device" => $device, "description" => $desc,  "slave_type" => $asduType,"object_address" => $objAddr,
            "points" => $point,"common_asdu" => $commonASDU, "short_pulse" => $short, "long_pulse" => $long, "select_before_execute" => $selectBeforeExecute, "operate_p1" => $operateP1,"operate_p2" => $operateP2,"updateon" => $currentTime
        );

        $status = $this->pModel->map_for_command->updateMappingDetails($mapDetails);

        if ($status === "success") {
            $this->iec104_command_mappedList = $this->pModel->map_for_command->getAllMappedList();
        }
        return $status;
    }

    public function deleteMappingCmd(){
        $mapid = $_POST['mapid'];
        $device = $_POST['device'];

        $status = $this->pModel->deleteIEC104Command($device, $mapid);

        if ($status === "success") {
            // $this->mdbus_iec104_command_unmapped = $this->pModel->modbus_str->getModbusIEC104Cmd_UnmappedList();
            $this->iec104_command_mappedList = $this->pModel->map_for_command->getAllMappedList();
            $this->do_unmappedList = $this->pModel->card->getDOUnmappedList();
        }
        return "success"; //test
    }
    #endregion
}
