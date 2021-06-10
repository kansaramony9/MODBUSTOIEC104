<?php
require_once 'controller/init.php';
include_once 'controller/digitalInputController.php';


/* Modbus Master Configuration Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxCallDigitalInput'])) {

    //if ajax call to get modbus and iec104 mapping details
    if ($_POST['ajaxCallDigitalInput'] === "getDIDetails") {

        $result = json_encode(initializeDigitalInputs()); //returns modbus and iec104 array
    }
   
    $_POST = array();

    echo $result;

    exit(); //returns the response to the ajax

}

?>
<!DOCTYPE html>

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
                        <h3 class="box-title">  Digital Input</h3>
                    </div>
                </div>
            </div>
        </div>

        <div class="row">
        <div class="col-md-3">
        </div>
            <div class="col-md-6">
                <div class="box">
                    <div class="box-header with-border">
                        <h3 class="box-title">Digital Input Log</h3>
                    </div>
                    <div class="box-body">
                        <div class="row">
                            <div class="col-md-12">
                                <div class="box-body table-responsive heightt">
                                    <table id="digitalInputTable" class="table display" width="100%">
                                       
                                    </table>

                                </div>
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

<?php include 'layout/footer.php';?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/digitalInput.js"></script>



</html>