<?php
include_once "model/Modbus_str.php";
include_once "model/Card.php";
include_once "model/Map.php";
include_once "model/Modbusconfig_tcp.php";
include_once "model/Modbus_iec104_map.php";

require_once 'controller/db_connection.php';

class profileModel
{
    public $db;

    public $modbus_str;
    public $card;
    public $map;
    public $modbus_iec104_map;
    public $modbusconfig_tcp;

    public function __construct()
    {
        $this->modbus_str = new Modbus_str();
        $this->card = new Card();
        $this->map = new Map();
        $this->modbusconfig_tcp = new Modbusconfig_tcp();
        $this->modbus_iec104_map = new Modbus_iec104_map();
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
            $status = $this->map->deleteMappingByMapId($r3['map']);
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
}
