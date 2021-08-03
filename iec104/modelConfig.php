<?php


require_once 'controller/init.php';
require_once 'controller/modelConfigController.php';

$user =  $_SESSION["uname"];


if($user !== "digi")
{
    $host  = $_SERVER['HTTP_HOST'];
    $uri   = rtrim(dirname($_SERVER['PHP_SELF']), '/\\');
    $extra = 'index.php';
    header("Location: http://$host$uri/$extra");
}
$modelConfigController = new modelConfigController();

$modelConfigController->render();

$modelListView = $modelConfigController->renderModelList();
$modelModbusListView = $modelConfigController->renderModelModbusList();
$modbusStrListView = $modelConfigController->renderModbusStr();



/*  Model Ajax Calls */
/* Get All Models Details */
if (isset($_POST) && !empty($_POST['getModelDetails'])) {

    $id = $_POST['getModelDetails']; // you can write the variable name same as input in form element.

    //Perform any operations on this variable and send in response whatever you want it will send the response to success function of jquery ajax and you can check response in `data`
    // echo json_encode( $cars[$days);
    
    $jsonData = json_encode($modelConfigController->modelList[(int) $id]);

    
    echo $jsonData;
    $_POST = array();
    exit(); //to avoid sending garbage
}
/* Get All Models Details */
if (isset($_POST) && !empty($_POST['getAllModels'])) {

    //Perform any operations on this variable and send in response whatever you want it will send the response to success function of jquery ajax and you can check response in `data`
    // echo json_encode( $cars[$days);
    $jsonData = json_encode($modelConfigController->modelList);
    
    echo $jsonData;
    $_POST = array();
    exit(); //to avoid sending garbage
}

/* Update Model Details */
if (isset($_POST) && !empty($_POST['ajaxModelCall'])) {

    if (strtolower($_POST['ajaxModelCall']) === "edit") // you can write the variable name same as input in form element.
    {
        $status = $modelConfigController->updateModel();
        // $jsonData = json_encode($modelConfigController->mdbus_DeviceList[(int) $rowid]);
        // $_POST = array();

        // if ($status === "success") {
        //     $mdbusView = $modelConfigController->renderModbusDeviceList();
        //     echo $mdbusView;

        // } else {
        //     echo $status;

        // }
        // echo "gg";

        // exit(); //returns the response to the ajax
    } else if (strtolower($_POST['ajaxModelCall']) === "add") // you can write the variable name same as input in form element.
    {
        $status = $modelConfigController->addModel();
        // $jsonData = json_encode($modelConfigController->mdbus_DeviceList[(int) $rowid]);
        // $_POST = array();

        // if ($status === "success") {
        //     $mdbusView = $modelConfigController->renderModbusDeviceList();
        //     echo $mdbusView;

        // } else {
        //     echo $status;

        // }
        // echo "gg";

        // exit(); //returns the response to the ajax
    } else if (strtolower($_POST['ajaxModelCall']) === "delete") // you can write the variable name same as input in form element.
    {
        $status = $modelConfigController->deleteModel();

        $_POST = array();

        if ($status === "success") {

            $modelListView = $modelConfigController->renderModelList();
            $modelModbusListView = $modelConfigController->renderModelModbusList();
            $modbusStrListView = $modelConfigController->renderModbusStr();

            echo json_encode(array("Model_Table" => $modelListView,"ModelModbus_Table" => $modelModbusListView, "ModbusStr_Table" => $modbusStrListView));

            exit();
        }
        // echo "gg";

    }
    $_POST = array();

    if ($status === "success") {
        $modelListView = $modelConfigController->renderModelList();

        echo $modelListView;

    } else {
        echo $status;

    }

    exit(); //returns the response to the ajax

}
/* Model Ajax Call ends */

/* Model Modbus ajax call*/

/* Get Model Modbus Details */
if (isset($_POST) && !empty($_POST['getModelModbusDetails'])) {

    $rowid = $_POST['getModelModbusDetails']; // you can write the variable name same as input in form element.

    //Perform any operations on this variable and send in response whatever you want it will send the response to success function of jquery ajax and you can check response in `data`
    // echo json_encode( $cars[$days);
    $jsonData = json_encode($modelConfigController->modelModbusList[(int) $rowid]);
    echo $jsonData;
    $_POST = array();
    exit(); //to avoid sending garbage
}

/* Update Model Modbus Details */
if (isset($_POST) && !empty($_POST['ajaxModelModbusCall'])) {

    if (strtolower($_POST['ajaxModelModbusCall']) === "edit") // you can write the variable name same as input in form element.
    {
        $status = $modelConfigController->updateModelModbusConfig();
        // $jsonData = json_encode($modelConfigController->mdbus_DeviceList[(int) $rowid]);
        // $_POST = array();
        $_POST = array();

        if ($status === "success") {

            $modelModbusListView = $modelConfigController->renderModelModbusList();
            $modbusStrListView = $modelConfigController->renderModbusStr();

            echo json_encode(array("ModelModbus_Table" => $modelModbusListView, "ModbusStr_Table" => $modbusStrListView));

            exit();
        }
    } else if (strtolower($_POST['ajaxModelModbusCall']) === "add") // you can write the variable name same as input in form element.
    {
        $status = $modelConfigController->addModelModbusConfig();
        // $jsonData = json_encode($modelConfigController->mdbus_DeviceList[(int) $rowid]);
        // $_POST = array();

        // if ($status === "success") {
        //     $mdbusView = $modelConfigController->renderModbusDeviceList();
        //     echo $mdbusView;

        // } else {
        //     echo $status;

        // }
        // echo "gg";

        // exit(); //returns the response to the ajax
    } else if (strtolower($_POST['ajaxModelModbusCall']) === "delete") // you can write the variable name same as input in form element.
    {

        
        $status = $modelConfigController->deleteModelModbusConfig();

        $_POST = array();
        

        if ($status === "success") {

            $modelModbusListView = $modelConfigController->renderModelModbusList();
            $modbusStrListView = $modelConfigController->renderModbusStr();

            echo json_encode(array("ModelModbus_Table" => $modelModbusListView, "ModbusStr_Table" => $modbusStrListView));

            exit();
        }
        // echo "gg";

    }
    $_POST = array();

    if ($status === "success") {
        $modelModbusListView = $modelConfigController->renderModelModbusList();

        echo $modelModbusListView;

    } else {
        echo $status;

    }

    exit(); //returns the response to the ajax

}
/* Model Modbus ajax call ends */

?>
<!-- Header -->
<?php include "layout/header.php";?>



<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


    <!-- Main content -->
    <section class="content">

<!-- Model View -->
        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Models</h3>
                        <div class="box-tools pull-right">
                            <button style="padding:3px 12px;" ; type="button" title="Add"
                                class="btn btn-success" data-toggle="modal"
                                data-target="#modelAddModal">
                                <i class="fa fa-plus">Add Model</i>
                            </button>
                           
                        </div>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive">
                                    
                                    <div id="modelTableHTMLLocation"><?php echo $modelListView; ?></div>
                                    

                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <!-- Model Modbus View -->
        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Model Modbus List</h3>
                        <div class="box-tools pull-right">
                           
                            <button style="padding:3px 12px;" ; type="button" title="Add"
                                class="btn btn-success " data-toggle="modal"
                                data-target="#modelModbusAddModal">
                                <i class="fa fa-plus">Add Model Modbus</i>
                            </button>
                        </div>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive">
                                    
                                    
                                    <div id="modelModbusTableHTMLLocation"><?php echo $modelModbusListView; ?></div>

                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>

        <!-- Model Modbus Str  -->
        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Model Modbus String</h3>
                        <div class="box-tools pull-right">
                           
                            
                        </div>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive">
                                    
                                    
                                    <div id="modbusStrTableHTMLLocation"><?php echo $modbusStrListView; ?></div>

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
<?php include 'modals.php';?>

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/modelConfig.js"></script>