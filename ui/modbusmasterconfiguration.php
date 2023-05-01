<?php
require_once 'controller/init.php';
require_once 'controller/modbusMasterConfigController.php';

$modbusMasterConfigController = new ModbusMasterConfigController();

// $configDetails = $modbusMasterConfigController->getConfigurationDetails();

/* Modbus Master Configuration Ajax calls */
if (isset($_POST) && !empty($_POST['ajaxCall'])) {

	//if ajax call to get configuration
	if ($_POST['ajaxCall'] === "getModbusMasterConfiguration") {

		$result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
	}
	//if ajax call to update rtu configuration
	else if (strtolower($_POST['ajaxCall']) === "editrtu") // you can write the variable name same as input name idas input in form element.
	{

		$status = $modbusMasterConfigController->updateRTUConfigurationDetails(); //updates configuration
		if ($status === "success") {
			$result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
		} else {
			$result = $status;
		}
	}

	//if ajax call to update modbus master tcp configuration
	else if (strtolower($_POST['ajaxCall']) === "edittcp") // you can write the variable name same as input name idas input in form element.
	{

		$status = $modbusMasterConfigController->updateTCPConfigurationDetails(); //updates configuration
		if ($status === "success") {
			$result = json_encode($modbusMasterConfigController->getConfigurationDetails()); //on successful updating retrieves previous data and updates it
		} else {
			$result = $status;
		}
	}

	$_POST = array();

	echo $result;

	exit(); //returns the response to the ajax

}

?>
<!DOCTYPE html>

<!-- Header -->
<?php include "layout/header.php"; ?>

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

		<form id="modbusMasterRTUConfigForm" method="get">
			<div class="row">
				<div class="col-md-2">
					</div>
				<!-- ======================= Modbus RTU Serial 1 Row ================================ -->
				<div class="col-md-4">
					<div class="box">
						<div class="box-header with-border">
							<h3 class="box-title">Modbus RTU Serial 1 Settings</h3>
						</div>
						<div class="box-body with-border">
							<input type="hidden" name="connection_type1" id="connection_type1" value="">
							<table class="table table-bordered table-striped">
								<!-- <tr>
									<td>1.</td>
									<td>Device ID :</td>
									<td><input type="text" class="slider form-control" id="description" value=""
											maxlength="30" required /></td>
								</tr> -->

								<tr>
									<th>Serial Port :</th>
									<td>
										<input type="text" class="slider form-control" name="serial_port1" id="serial_port1" value="" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" name="serial_port" id="serial_port" required>
											<option value="">Select</option>
											<option value="ttymxc4">ttymxc4</option>
											<option value="ttymxc1">ttymxc1</option>
											<option value="ttymxc2">ttymxc2</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Baud Rate :</th>
									<td>
										<select class="slider form-control" style="cursor: pointer;" name="baudrate1" id="baudrate1" required>
											<option value="">Select</option>
											<option value="300">300</option>
											<option value="600">600</option>
											<option value="1200">1200</option>
											<option value="2400">2400</option>
											<option value="4800">4800</option>
											<option value="9600">9600</option>
											<option value="19200">19200</option>
											<option value="38400">38400</option>
										</select>
									</td>
								</tr>
								<tr>
									<th>Data Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="databits1" id="databits1" value="8" readonly />

										<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											<option value="8">8</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Stop Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="stopbits1" id="stopbits1" value="1" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" id="stopbit" readonly>
											<option value="1">1</option>
											<option value="2">2</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Parity :</th>
									<td>
										<!-- <input type="text" class="slider form-control" name="parity" id="parity" value="none" readonly /> -->
										<select class="slider form-control" style="cursor: pointer;" name="parity1" id="parity1">
											<option value="0">None</option>
											<option value="1">Odd</option>
											<option value="2">Even</option>
										</select>
									</td>
								</tr>

							</table>
						</div>
						<br />
					</div>
				</div>
				<!-- ======================= Modbus RTU Serial 1Row Ends ================================ -->
				<!-- ======================= Modbus RTU Serial 2 Row ================================ -->
				<div class="col-md-4">
					<div class="box">
						<div class="box-header with-border">
							<h3 class="box-title">Modbus RTU Serial 2 Settings</h3>
						</div>
						<div class="box-body with-border">
						<input type="hidden" name="connection_type2" id="connection_type2" value="">

							<table class="table table-bordered table-striped">
								<!-- <tr>
									<td>1.</td>
									<td>Device ID :</td>
									<td><input type="text" class="slider form-control" id="description" value=""
											maxlength="30" required /></td>
								</tr> -->

								<tr>
									<th>Serial Port :</th>
									<td>
										<input type="text" class="slider form-control" name="serial_port2" id="serial_port2" value="" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" name="serial_port" id="serial_port" required>
											<option value="">Select</option>
											<option value="ttymxc4">ttymxc4</option>
											<option value="ttymxc1">ttymxc1</option>
											<option value="ttymxc2">ttymxc2</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Baud Rate :</th>
									<td>
										<select class="slider form-control" style="cursor: pointer;" name="baudrate2" id="baudrate2" required>
											<option value="">Select</option>
											<option value="300">300</option>
											<option value="600">600</option>
											<option value="1200">1200</option>
											<option value="2400">2400</option>
											<option value="4800">4800</option>
											<option value="9600">9600</option>
											<option value="19200">19200</option>
											<option value="38400">38400</option>
										</select>
									</td>
								</tr>
								<tr>
									<th>Data Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="databits2" id="databits2" value="8" readonly />

										<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											<option value="8">8</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Stop Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="stopbits2" id="stopbits2" value="1" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" id="stopbit" readonly>
											<option value="1">1</option>
											<option value="2">2</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Parity :</th>
									<td>
										<!-- <input type="text" class="slider form-control" name="parity" id="parity" value="none" readonly /> -->
										<select class="slider form-control" style="cursor: pointer;" name="parity2" id="parity2">
											<option value="0">None</option>
											<option value="1">Odd</option>
											<option value="2">Even</option>
										</select>
									</td>
								</tr>

							</table>
						</div>
						<br />
					</div>
				</div>
				<!-- ======================= Modbus RTU Serial 2 Row Ends ================================ -->
			</div>
			<div class="row">
				<center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit' name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button></center>

			</div>
		</form>

	</section>
	<!-- /.content -->
</div>
<!-- /.content-wrapper -->

<!-- Modals -->

<?php include 'layout/footer.php'; ?>

<?php
include 'scrollupp.php';
?>
<script src="assets/js/modbusmasterconfiguration.js"></script>



</html>