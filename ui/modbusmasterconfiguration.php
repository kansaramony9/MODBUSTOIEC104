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

		
		<div class="row">
			<!-- <div class="col-md-3">
			</div> -->
				<!-- ======================= Modbus RTU Serial 1 Row ================================ -->

			<div class="col-md-6">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Modbus Serial RS485 1</h3>
					</div>
					<form id="modbusMasterRTU1ConfigForm" method="get">
						<div class="box-body with-border">
							<input type="hidden" name="connection_type" id="connection_type1" value="1">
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
										<input type="text" class="slider form-control" name="serial_port" id="serial_port_1" value="" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" name="serial_port" id="serial_port" required>
											<option value="">Select</option>
											<option value="ttyUSB0">ttyUSB0</option>
											<option value="ttyUSB1">ttyUSB1</option>
											<option value="ttyUSB2">ttyUSB2</option>
											<option value="ttyUSB3">ttyUSB3</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Baud Rate :</th>
									<td>
										<select class="slider form-control" style="cursor: pointer;" name="baudrate" id="baudrate_1" required>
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
										<input type="text" class="slider form-control" name="databits" id="databits_1" value="8" readonly />

										<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											 <option value="8">8</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Stop Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="stopbits" id="stopbits_1" value="1" readonly />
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
										<select class="slider form-control" style="cursor: pointer;" name="parity" id="parity_1">
											<option value="0">None</option>
											<option value="1">Odd</option>
											<option value="2">Even</option>
										</select>
									</td>
								</tr>

							</table>
						</div>
						<div>
							<center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit' name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button></center>

						</div>
						<br />
					</form>
				</div>
			</div>
				<!-- ======================= Modbus RTU Serial 1 Row ================================ -->

				<!-- ======================= Modbus RTU Serial 2 Row ================================ -->

			<div class="col-md-6">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Modbus Serial RS485 2</h3>
					</div>
					<form id="modbusMasterRTU2ConfigForm" method="get">
						<div class="box-body with-border">
							<input type="hidden" name="connection_type" id="connection_type2" value="2">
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
										<input type="text" class="slider form-control" name="serial_port" id="serial_port_2" value="" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" name="serial_port" id="serial_port" required>
											<option value="">Select</option>
											<option value="ttyUSB0">ttyUSB0</option>
											<option value="ttyUSB1">ttyUSB1</option>
											<option value="ttyUSB2">ttyUSB2</option>
											<option value="ttyUSB3">ttyUSB3</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Baud Rate :</th>
									<td>
										<select class="slider form-control" style="cursor: pointer;" name="baudrate" id="baudrate_2" required>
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
										<input type="text" class="slider form-control" name="databits" id="databits_2" value="8" readonly />

										<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											 <option value="8">8</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Stop Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="stopbits" id="stopbits_2" value="1" readonly />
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
										<select class="slider form-control" style="cursor: pointer;" name="parity" id="parity_2">
											<option value="0">None</option>
											<option value="1">Odd</option>
											<option value="2">Even</option>
										</select>
									</td>
								</tr>

							</table>
						</div>
						<div>
							<center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit' name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button></center>

						</div>
						<br />
					</form>
				</div>
			</div>
				<!-- ======================= Modbus RTU Serial 2 Row ================================ -->

				<!-- ======================= Modbus RTU Serial 3 Row ================================ -->

			<div class="col-md-6">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Modbus Serial RS485 3</h3>
					</div>
					<form id="modbusMasterRTU3ConfigForm" method="get">
						<div class="box-body with-border">
							<input type="hidden" name="connection_type" id="connection_type3" value="3">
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
										<input type="text" class="slider form-control" name="serial_port" id="serial_port_3" value="" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" name="serial_port" id="serial_port" required>
											<option value="">Select</option>
											<option value="ttyUSB0">ttyUSB0</option>
											<option value="ttyUSB1">ttyUSB1</option>
											<option value="ttyUSB2">ttyUSB2</option>
											<option value="ttyUSB3">ttyUSB3</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Baud Rate :</th>
									<td>
										<select class="slider form-control" style="cursor: pointer;" name="baudrate" id="baudrate_3" required>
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
										<input type="text" class="slider form-control" name="databits" id="databits_3" value="8" readonly />

										<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											 <option value="8">8</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Stop Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="stopbits" id="stopbits_3" value="1" readonly />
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
										<select class="slider form-control" style="cursor: pointer;" name="parity" id="parity_3">
											<option value="0">None</option>
											<option value="1">Odd</option>
											<option value="2">Even</option>
										</select>
									</td>
								</tr>

							</table>
						</div>
						<div>
							<center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit' name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button></center>

						</div>
						<br />
					</form>
				</div>
			</div>
				<!-- ======================= Modbus RTU Serial 3 Row ================================ -->

				<!-- ======================= Modbus RTU Serial 4 Row ================================ -->

			<div class="col-md-6">
				<div class="box">
					<div class="box-header with-border">
						<h3 class="box-title">Modbus Serial RS485 4</h3>
					</div>
					<form id="modbusMasterRTU4ConfigForm" method="get">
						<div class="box-body with-border">
							<input type="hidden" name="connection_type" id="connection_type4" value="4">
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
										<input type="text" class="slider form-control" name="serial_port" id="serial_port_4" value="" readonly />
										<!-- <select class="slider form-control" style="cursor: pointer;" name="serial_port" id="serial_port" required>
											<option value="">Select</option>
											<option value="ttyUSB0">ttyUSB0</option>
											<option value="ttyUSB1">ttyUSB1</option>
											<option value="ttyUSB2">ttyUSB2</option>
											<option value="ttyUSB3">ttyUSB3</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Baud Rate :</th>
									<td>
										<select class="slider form-control" style="cursor: pointer;" name="baudrate" id="baudrate_4" required>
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
										<input type="text" class="slider form-control" name="databits" id="databits_4" value="8" readonly />

										<!-- <select class="slider form-control" style="cursor: pointer;" id="databit">
											<option value="7">7</option>
											 <option value="8">8</option>
										</select> -->
									</td>
								</tr>
								<tr>
									<th>Stop Bits :</th>
									<td>
										<input type="text" class="slider form-control" name="stopbits" id="stopbits_4" value="1" readonly />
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
										<select class="slider form-control" style="cursor: pointer;" name="parity" id="parity_4">
											<option value="0">None</option>
											<option value="1">Odd</option>
											<option value="2">Even</option>
										</select>
									</td>
								</tr>

							</table>
						</div>
						<div>
							<center><button class="btn  btn-success btn-lg" style="width: 11%;" type='Submit' name='save' value='save'><i class="fa fa-save"></i>&nbsp;&nbsp; Save</button></center>

						</div>
						<br />
					</form>
				</div>
			</div>
				<!-- ======================= Modbus RTU Serial 4 Row ================================ -->
		</div>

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