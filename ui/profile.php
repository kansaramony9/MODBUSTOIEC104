<?php
require_once 'controller/init.php';
require_once 'controller/profileController.php';

$profileController = new profileController();
$profileController->render();

$mdbusView = $profileController->renderModbusDeviceList();

$aidiListVIew = $profileController->renderAIDIList();
$iec104SlaveMappingListView = $profileController->renderiec104SlaveMappingList();
$iec104SlaveCmdMappingListView = $profileController->renderiec104SlaveCmdMappingList();


/*  Modbus Ajax Calls */

/* Get Modbus Details */
if (isset($_POST) && !empty($_POST['getDeviceDetails'])) {

    $rowid = $_POST['getDeviceDetails']; // you can write the variable name same as input in form element.

    //Perform any operations on this variable and send in response whatever you want it will send the response to success function of jquery ajax and you can check response in `data`
    // echo json_encode( $cars[$days);
    $jsonData = json_encode($profileController->mdbus_DeviceList[(int) $rowid]);
    echo $jsonData;
    $_POST = array();
    exit(); //to avoid sending garbage
}

/* Update Modbus Device Details */
if (isset($_POST) && !empty($_POST['ajaxModbusCall'])) {

    if (strtolower($_POST['ajaxModbusCall']) === "edit") // you can write the variable name same as input in form element.
    {
        $status = $profileController->updateModbusDevice();
        // $jsonData = json_encode($profileController->mdbus_DeviceList[(int) $rowid]);
        // $_POST = array();

        // if ($status === "success") {
        //     $mdbusView = $profileController->renderModbusDeviceList();
        //     echo $mdbusView;

        // } else {
        //     echo $status;

        // }
        // echo "gg";

        // exit(); //returns the response to the ajax
    } else if (strtolower($_POST['ajaxModbusCall']) === "add") // you can write the variable name same as input in form element.
    {
        $status = $profileController->addModbusDevice();
        // $jsonData = json_encode($profileController->mdbus_DeviceList[(int) $rowid]);
        // $_POST = array();

        // if ($status === "success") {
        //     $mdbusView = $profileController->renderModbusDeviceList();
        //     echo $mdbusView;

        // } else {
        //     echo $status;

        // }
        // echo "gg";

        // exit(); //returns the response to the ajax
    } else if (strtolower($_POST['ajaxModbusCall']) === "delete") // you can write the variable name same as input in form element.
    {
        $status = $profileController->deleteModbusDevice();

        $_POST = array();
        $iec104SlaveMappingListView = $profileController->renderiec104SlaveMappingList();

        if ($status === "success") {

            $mdbusView = $profileController->renderModbusDeviceList();
            $iec104SlaveMappingListView = $profileController->renderiec104SlaveMappingList();
            $iec104CmdMappingListView = $profileController->renderiec104SlaveCmdMappingList();

            echo json_encode(array("Modbus_Table" => $mdbusView, "IEC104_Table" => $iec104SlaveMappingListView, "IEC104Cmd_Table" => $iec104CmdMappingListView));

            exit();
        }
        // echo "gg";

    }
    $_POST = array();

    if ($status === "success") {
        $mdbusView = $profileController->renderModbusDeviceList();

        echo $mdbusView;
    } else {
        echo $status;
    }

    exit(); //returns the response to the ajax

}
/* Modbus Ajax Call ends */

/* AIDI  Ajax Calls */
/* Get AIDI Details */
if (isset($_POST) && !empty($_POST['getaidiDetails'])) {

    $aidiID = $_POST['getaidiDetails'];

    // echo json_encode( $cars[$days);
    $jsonData = json_encode($profileController->aidi_List[(int) $aidiID]);
    $_POST = array();

    echo $jsonData;
    exit(); //to avoid sending garbage
}
if (isset($_POST) && !empty($_POST['ajaxAIDICall'])) {

    if (strtolower($_POST['ajaxAIDICall']) === "edit") // you can write the variable name same as input in form element.
    {
        $status = $profileController->updateAIDI();
    }
    if (strtolower($_POST['ajaxAIDICall']) === "editgpio") // you can write the variable name same as input in form element.
    {
        $status = $profileController->updateAIDI_GPIO();
    }


    if ($status === "success") {
        $aidiListVIew = $profileController->renderAIDIList();
        echo $aidiListVIew;
    } else {
        echo $status;
    }
    $_POST = array();

    exit(); //to avoid sending garbage

}
/* AIDI  Ajax ends here */

/* Map Ajax Calls */

/* Get Unmapped Device List */
if (isset($_POST) && !empty($_POST['getUnmappedList'])) {

    $mapid = $_POST['getUnmappedList'];
    $unmappedList = $profileController->getAllUnmappedDeviceList(); //returns array of unmapped devices
    echo json_encode($unmappedList);
    $_POST = array();
    exit(); //to avoid sending garbage
}
/* Get Unmapped Device List ends */

/* Get last inserted object address */
if (isset($_POST) && !empty($_POST['getObjectAddressList'])) {

    
    $mapid = $_POST['mapid'];

    $list = $profileController->pModel->getAllMappedObjectAddress($mapid); //returns array of unmapped devices(); //returns array of unmapped devices
    // $list = $profileController->pModel->modbu    s_iec104_map->getObjectAddressList($mapid); //returns array of unmapped devices(); //returns array of unmapped devices
    echo json_encode($list);
    $_POST = array();
    exit(); //to avoid sending garbage
}

/* Get Mapping listing by rowid */
if (isset($_POST) && !empty($_POST['getModbusAddrMapList'])) {

    $rowid = $_POST['getModbusAddrMapList'];
    $unmappedList = $profileController->pModel->modbus_iec104_map->getModbusMappingByRowId($rowid); //returns array of unmapped devices(); //returns array of unmapped devices
    echo json_encode($unmappedList);
    $_POST = array();
    exit(); //to avoid sending garbage
}

/* Get Mapping listing by modbus address */
if (isset($_POST) && !empty($_POST['getModbusAddrMapList'])) {

    $modbusAddr = $_POST['getModbusAddrMapList'];
    $unmappedList = $profileController->pModel->modbus_iec104_map->getBitMaskingRowsByModbusAddr($modbusAddr); //returns array of unmapped devices(); //returns array of unmapped devices
    echo json_encode($unmappedList);
    $_POST = array();
    exit(); //to avoid sending garbage
}

/* Get Mapping Details */
if (isset($_POST) && !empty($_POST['getMappingDetails'])) {

    $mapid = $_POST['getMappingDetails'];
    $iec104Str = $profileController->iec104_mappedList[(int) $mapid];
    $mappedObjAddrList = $profileController->pModel->getAllMappedObjectAddress($mapid,1); //returns array of unmapped devices(); //returns array of mapped devices
    // $mappedObjAddrList = $profileController->pModel->modbus_iec104_map->getObjectAddressList($mapid); //returns array of unmapped devices(); //returns array of mapped devices
    $mappedModbusList = $profileController->pModel->modbus_iec104_map->getModbusMappingByRowId(intval($iec104Str['device'])); //returns array of mapped modbus devices(); //returns array of unmapped devices

    // echo json_encode( $cars[$days);
    $jsonData = json_encode(["map_str" => $iec104Str , "mapped_iec104_addr_list" => $mappedObjAddrList, "modbus_mapped_list" =>  $mappedModbusList ]);
    echo $jsonData;
    $_POST = array();
    exit(); //to avoid sending garbage
}
/* Get function type for add map dropdown bifercation for modbus device */

/* IF function type 1 or 2 then Digital, 3 or 4 then Analog*/

if (isset($_POST) && !empty($_POST['getFunctionType'])) {

    $rowid = $_POST['getFunctionType'];

    $ftype = json_encode($profileController->mdbus_DeviceList[(int) $rowid]);
    echo $ftype;
    $_POST = array();

    exit();
}
if (isset($_POST) && !empty($_POST['ajaxMapCall'])) {

    if (strtolower($_POST['ajaxMapCall']) === "edit") // you can write the variable name same as input in form element.
    {
        $status = $profileController->updateMappingDetails();
    }

    if (strtolower($_POST['ajaxMapCall']) === "add") // you can write the variable name same as input in form element.
    {
        $status = $profileController->addMappingDetails();
    }
    if (strtolower($_POST['ajaxMapCall']) === "delete") // you can write the variable name same as input in form element.
    {

        $status = $profileController->deleteMapping();
    }

    if ($status === "success") {
        $iec104SlaveMappingListView = $profileController->renderiec104SlaveMappingList();
        echo $iec104SlaveMappingListView;
    } else {                                           
        echo $status;
    }
    $_POST = array();

    exit(); //to avoid sending garbage

}
/* Map  Ajax Calls ends */

/* Command Map Ajax call*/

/* Get Unmapped Device List  */
if (isset($_POST) && !empty($_POST['getCmdUnmappedList'])) {

    $mapid = $_POST['getCmdUnmappedList'];
    $unmappedList = $profileController->getAllCmdUnmappedDeviceList(); //returns array of unmapped devices
    echo json_encode($unmappedList);
    $_POST = array();
    exit(); //to avoid sending garbage
}

/* Get Command Mapping listing by modbus rowid */
if (isset($_POST) && !empty($_POST['getModbusAddrCmdMapList'])) {

    $rowid = $_POST['getModbusAddrCmdMapList'];
    $unmappedList = $profileController->pModel->modbus_str->getCmdMappedModbusAddrByRowId($rowid); //returns array of modbus mapped address
    echo json_encode($unmappedList);
    $_POST = array();
    exit(); //to avoid sending garbage
}

/* Get Command mapping details for by mapid */
if (isset($_POST) && !empty($_POST['getCmdMappingDetails'])) {

    $mapid = $_POST['getCmdMappingDetails'];
    $iec104Str = $profileController->iec104_command_mappedList[(int) $mapid];
    $mappedObjAddrList = $profileController->pModel->getAllMappedObjectAddress($mapid,2); //returns array of unmapped devices(); //returns array of mapped devices
    // $mappedObjAddrList = $profileController->pModel->modbus_iec104_map->getObjectAddressList($mapid); //returns array of unmapped devices(); //returns array of mapped devices
    $mappedModbusList = []; //returns array of mapped modbus address

    // echo json_encode( $cars[$days);
    $jsonData = json_encode(["map_str" => $iec104Str , "mapped_iec104_addr_list" => $mappedObjAddrList, "modbus_mapped_list" =>  $mappedModbusList ]);
    echo $jsonData;
    $_POST = array();
    exit(); //to avoid sending garbage
}

if (isset($_POST) && !empty($_POST['ajaxMapCmdCall'])) {

    if (strtolower($_POST['ajaxMapCmdCall']) === "edit") // you can write the variable name same as input in form element.
    {
        $status = $profileController->updateMappingDetailsCmd();
    }

    if (strtolower($_POST['ajaxMapCmdCall']) === "add") // you can write the variable name same as input in form element.
    {
        $status = $profileController->addMappingDetailsCmd();
    }

    if (strtolower($_POST['ajaxMapCmdCall']) === "delete") // you can write the variable name same as input in form element.
    {

        $status = $profileController->deleteMappingCmd();
    }

    if ($status === "success") {
        $iec104SlaveMappingListView = $profileController->renderiec104SlaveCmdMappingList();
        echo $iec104SlaveMappingListView;
    } else {                                           
        echo $status;
    }
    $_POST = array();

    exit(); //to avoid sending garbage

}

/* Command Map Ajax Calls ends */

?>
<!-- Header -->
<?php include "layout/header.php"; ?>



<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


    <!-- Main content -->
    <section class="content">
        <div class="row">
            <div class="col-md-12">
                <div class="alert alert-info alert-dismissible">
                    
                    <h4><i class="icon fa fa-info"></i> Info for Adding DI Card!</h4>
                    <b>Set below values before saving/updating for DI Card</b>
                    <ol type="1">
                        <li>Function Type :- 03 "Read Holding Register"</li>
                        <li>Data Format :- "Unsigned Int16"</li>
                        <li>Start Address :- I2C card address in decimal. For e.g. starting from 20 "21"</li>
                        <li>No. of Points :- 1</li>
                        <li>Select :- "DI Card"</li>
                    </ol>
                </div>
            </div>
        </div>

        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Modbus Device</h3>
                        <div class="box-tools pull-right">
                            <button style="padding:3px 12px;" ; type="button" title="Add" class="btn btn-success pull-right" data-toggle="modal" data-target="#modbusDeviceAddModal">
                                <i class="fa fa-plus">Add Device</i>
                            </button>
                        </div>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive">

                                    <div id="modbusDeviceTable"><?php echo $mdbusView; ?></div>
                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <!--------------------AI/DI/DO-------------------------->
        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Device IO Configuration </h3>
                        <div class="box-tools pull-right">

                        </div>
                    </div>
                    <div class=" box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body ">

                                    <div id="aidiTable"><?php echo $aidiListVIew; ?></div>
                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <!-----  Mapping start ----->

        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">IEC 104 Mapping (Slave To Master in Monitoring Direction) </h3>
                        <div class="box-tools pull-right">
                            <button style="padding:3px 12px;" type="button" title="Add" class="btn btn-success pull-right" data-toggle="modal" data-target="#addMapModal" id="addMapButton">
                                <i class="fa fa-plus">Add Map</i>
                            </button>
                        </div>
                    </div>
                    <div class=" box-body table-responsive">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body ">

                                    <div id="iec104SlaveMappingTable"><?php echo $iec104SlaveMappingListView; ?></div>
                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <!-----  IEC104 Command Mapping start ----->

        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">IEC 104 Mapping (Master To Slave in Control Direction)</h3>
                        <div class="box-tools pull-right">
                            <button style="padding:3px 12px;" type="button" title="Add" class="btn btn-success pull-right" data-toggle="modal" data-target="#addCmdMapModal" id="addCmdMapButton">
                                <i class="fa fa-plus">Add Command Map</i>
                            </button>
                        </div>
                    </div>
                    <div class=" box-body table-responsive">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body ">

                                    <div id="iec104SlaveCmdMappingTable"><?php echo $iec104SlaveCmdMappingListView; ?></div>
                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>

    </section>
    <!-- /.content -->
</div>
<!-- /.content-wrapper -->

<!-- Modals -->
<?php include 'modals.php'; ?>

<?php include 'layout/footer.php'; ?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/addMappingElement.js"></script>
<!-- <script src="assets/js/addFormElement.js"></script> -->
<script src="assets/js/profile.js"></script>
<script src="assets/js/profileIEC104Cmd.js"></script>