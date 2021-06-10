<?php
require_once 'controller/init.php';
require_once 'controller/digitalOutController.php';
require_once 'controller/profileController.php';

$profileController = new profileController();
$profileController->render();

// $mdbusView = $profileController->renderModbusDeviceList();
$doView = $profileController->renderDOList();

$aidiListVIew = $profileController->renderAIDIList();
$iec104SlaveMappingListView = $profileController->renderiec104SlaveMappingList();

/* DO  Ajax Calls */
/* Get DO Details */
if (isset($_POST) && !empty($_POST['getDODetails'])) {

    $doRowID = $_POST['getDODetails'];

    // echo json_encode( $cars[$days);
    $jsonData = json_encode($profileController->do_List[(int) $doRowID]);
    $_POST = array();

    echo $jsonData;
    exit(); //to avoid sending garbage
}
if (isset($_POST) && !empty($_POST['ajaxCallDigitalOut'])) {

     /* Toggle DO status */

     if ($_POST['ajaxCallDigitalOut'] === "toggle") {
        $gpio = $_POST['gpio'];
        $status = $_POST['gpioStatus'];

        $result = toggleGPIO($gpio,$status);

        $_POST = array();

    }else if ($_POST['ajaxCallDigitalOut'] === "toggleAll") {
        $gpios = $_POST['gpios'];
        $status = $_POST['status'];

        $result = toggleAllGPIO($gpios,$status);

        $_POST = array();

    }
    echo $result;
    exit(); //to avoid sending garbage
}
if (isset($_POST) && !empty($_POST['ajaxDOCall'])) {

    if (strtolower($_POST['ajaxDOCall']) === "edit") // you can write the variable name same as input in form element.
    {
        $status = $profileController->updateDODetails();

    }

    if ($status === "success") {
        $aidiListVIew = $profileController->renderDOList();
        echo $aidiListVIew;
    } else {
        echo $status;
    }
    $_POST = array();

    exit(); //to avoid sending garbage

}
/* DO  Ajax ends here */


?>
<!-- Header -->
<?php include "layout/header.php";?>



<!-- Content Wrapper. Contains page content -->
<div class="content-wrapper">


    <!-- Main content -->
    <section class="content">


        <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Digital Out</h3>
                        <div class="box-tools pull-right">

                        </div>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-1">
                                <button style="padding:3px 12px;"  type="button" title="Add"
                                    class="btn btn-success btn-lg" id="allDO_OnBtn" 
                                    >
                                    Set All On
                                </button>


                            </div>

                            <div class="col-md-1">
                                <button style="padding:3px 12px;" ; type="button" title="Add"
                                    class="btn btn-success btn-lg"  id="allDO_OffBtn">
                                    Set All Off
                                </button>


                            </div>
                            <div class="col-md-12">
                                <div class="box-body table-responsive">

                                    <div id="doView"><?php echo $doView; ?></div>
                                </div>
                            </div>
                        </div>
                    </div>
                </div>
            </div>
        </div>
        <!-- <div class="row">
            <div class="col-md-12">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Modbus Device</h3>
                        <div class="box-tools pull-right">
                            <button style="padding:3px 12px;" ; type="button" title="Add"
                                class="btn btn-success pull-right" data-toggle="modal"
                                data-target="#modbusDeviceAddModal">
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
        </div> -->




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
<script src="assets/js/digitalOut.js"></script>