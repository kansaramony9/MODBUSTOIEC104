<?php
include_once "model/Modbus_str.php";
include_once "model/Map.php";

require_once 'controller/db_connection.php';

class profileModel
{
    public $db;

    public $modbus_str;
    public $map;

    public function __construct()
    {
        $this->modbus_str = new Modbus_str();
        $this->map = new Map();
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

    public function deleteModbusDevice($rowid)
    {

        $r3 = $this->modbus_str->getDeviceInfo($rowid);
        if ($r3['map'] != '0') {
            $status = $this->map->deleteMappingByMapId($r3['map']);
        }

        $status = $this->modbus_str->delete($rowid);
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

        $this->modbus_str->updateMap('0', $rowid);
        $status = $this->map->deleteMappingByMapId($mapid);
        return $status;

    }
    public function getAvailablePort()
    {

    }

}
