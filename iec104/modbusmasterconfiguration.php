<?php
require_once 'controller/init.php';
require_once 'controller/modbusMasterConfigController.php';

$modbusMasterConfigController = new ModbusMasterConfigController();

$configDetails = $modbusMasterConfigController->getConfigurationDetails();

/* Modbus Master Configuration Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxCall'])) {

    //if ajax call to get configuration
    if ($_POST['ajaxCall'] === "getModbusMasterConfiguration") {

        $result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
    }
    //if ajax call to update configuration
    else if (strtolower($_POST['ajaxCall']) === "edit") // you can write the variable name same as input name idas input in form element.
    {

        $status = $modbusMasterConfigController->updateConfigurationDetails(); //updates configuration
        if ($status === "success") {
            $result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
        } else {
            $result = $status;
        }
    }
    //if ajax call to enable port
    else if (strtolower($_POST['ajaxCall']) === "enable") // you can write the variable name same as input name idas input in form element.
    {

        $result = $modbusMasterConfigController->enablePort(); //updates configuration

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
						<h3 class="box-title">Modbus Master Configuration</h3>
					</div>
				</div>
			</div>
		</div>
		<div class="row">
					<div class="col-md-6">
						<div class="alert alert-info alert-dismissible">

							<h4><i class="icon fa fa-info"></i> On disabling port will delete all modbus master device added !</h4>

						</div>
					</div>
				</div>
		<div class="row">
<?php foreach ($configDetails as $details) {

    ?>
			<div class="col-md-6">
				<form id="modbusMasterConfigForm" method="post">

					<div class="box">
						<div class="box-header with-border">
							<h3 class="box-title">Serial Port <?php echo $details["port"]; ?></h3>
							<span class="pull-right"><input type="checkbox" name="enableSwitch" id="enableSwitch"  data-toggle="toggle"
									data-onstyle="success" data-offstyle="danger"
									 <?php if ($details["enable"]) {echo "checked";}?>
							>
							</span>

						</div>
						<div class="box-body">
							<div class="box-body with-border">
							<input type="hidden" name="port" id="port" value="<?php echo $details["port"]; ?>"/>
								<table class="table table-bordered table-striped">
									<!-- <tr>
									<td>1.</td>
									<td>Device ID :</td>
									<td><input type="text" class="slider form-control" id="description" value=""
											maxlength="30" required /></td>
								</tr> -->

									<tr>
										<th>Baud Rate :</th>
										<td>
											<select class="slider form-control" style="cursor: pointer;" name="baudrate"
												id="baudrate" required>
												<option value="">Select</option>
												<?php
$BaudRates = array(1200, 4800, 9600, 19200);
    foreach ($BaudRates as $b) {
        if ($b == $details["baudrate"]) {
            echo "<option value=\"$b\" selected>$b</option>";
        } else {
            echo "<option value=\"$b\">$b</option>";
        }
    }
    ?>

												<!-- <option value="1200" >1200</option>
												<option value="4800">4800</option>
												<option value="9600">9600</option>
												<option value="19200">19200</option> -->
											</select>
										</td>
									</tr>
									<tr>
										<th>Data Bits :</th>
										<td>
											<input type="text" class="slider form-control" name="databits" id="databits"
												value="8" readonly />

											<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											 <option value="8">8</option>
										</select> -->
										</td>
									</tr>
									<tr>
										<th>Stop Bits :</th>
										<td>
											<input type="text" class="slider form-control" name="stopbits" id="stopbits"
												value="1" readonly />
											<!-- <select class="slider form-control" style="cursor: pointer;" id="stopbit" readonly>
											<option value="1">1</option>
											<option value="2">2</option>
										</select> -->
										</td>
									</tr>
									<tr>
										<th>Parity :</th>
										<td>
											<input type="text" class="slider form-control" name="parity" id="parity"
												value="none" readonly />
										</td>
									</tr>

								</table>
							</div>
							<div>
								<center><button class="btn  btn-success btn-lg" type='submit'
										name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button>
								</center>

							</div>
							<br />
						</div>
					</div>
				</form>

			</div>
			<?php
}
?>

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
<script src="assets/js/modbusmasterconfiguration.js"></script>



</html>