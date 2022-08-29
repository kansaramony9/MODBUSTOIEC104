<!-- Add Modbus Device -->
<div class="modal fade" id="modbusDeviceAddModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:150%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Add Modbus
						Device&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="addModbusModalForm" method="get">
					<table class="table table-bordered">
						<tr>
							<td>1.</td>
							<td>Slave Address <span class="required">*</span></td>
							<td>
								<input type="number" name="sadd" id="sadd" min="1" max="255" class="slider form-control"
									required>
							</td>
						</tr>
						<tr>
							<td>2.</td>
							<td>Description<span class="required">*</span></td>
							<td><input type="text" name="desc" id="desc" maxlength="20" class="slider form-control"
									required>
							</td>
						</tr>
						<tr>
							<td>3.</td>
							<td>Function Type<span class="required">*</span></td>
							<td>
								<select class="form-control select2" id="ftype" name="ftype"
									onchange="onFunctionTypeChange('ftype','dtype','llimit','ulimit')" required>
									<option value="">Select</option>
									<?php
									// for ($i = 0; $i < sizeof($); $i++) {
									//     echo "<option value='$sid[$i]' > $stype[$i] </option>";
									// }

									foreach ($profileController->mdbus_functionTypeList as $id => $type) {
										echo "<option value='$id' > $type </option>";
									}
									?>
								</select>
							</td>
						</tr>
						<tr>
							<td>4.</td>
							<td>Data Format<span class="required">*</span></td>
							<td>
								<select class="form-control select2" id="dtype" name="dtype"
									onchange="onDataFormatChange(this.value,'addModbusModalForm')" required>
									<option value="">Select</option>
									<?php
									// for ($iw = 0; $iw < sizeof($did); $iw++) {

									//     echo "<option value='$did[$iw]' > $dtype[$iw] </option>";

									// }
									foreach ($profileController->mdbus_dataFormatList as $id => $format) {

										echo "<option value='$id' > $format </option>";
									}
									?>
								</select>
							</td>
						</tr>

						<tr>
							<td>5.</td>
							<td>Start Address<span class="required">*</span></td>
							<td><input type="number" name="startadd" id="startadd" min="1" max="65535"
									class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>6.</td>
							<td>No. of Points<span class="required">*</span></td>
							<td><input type="number" name="point" id="point" min="0" max="50"
									class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>7.</td>
							<td>value lower limit<span class="required">*</span></td>
							<td><input type="number" id="llimit" name="llimit" class="slider form-control"
									value="-100000" required>
							</td>
						</tr>
						<tr>
							<td>8.</td>
							<td>value upper limit<span class="required">*</span></td>
							<td><input type="number" id="ulimit" name="ulimit" class="slider form-control"
									value="100000" required>
							</td>
						</tr>
						<tr>
							<td>9.</td>
							<td>Select<span class="required">*</span></td>
							<td>
								<select class="form-control select2" name="connection_type" id="connection_type"
									onchange="onConnectionTypeChange(this.value,'modbusDeviceAddModal')" required>
									<option value="">Select</option>
									<?php
									// for ($i = 0; $i < sizeof($sid); $i++) {
									//     echo "<option value='$sid[$i]' > $stype[$i] </option>";
									// }

									foreach ($profileController->connection_typeList as $id => $type) {
										echo "<option value='$id' > $type </option>";
									}
									?>
								</select>
							</td>
						</tr>

						<tr id="modbusTcpIPField">
							<td>10.</td>
							<td>IP Settings<span class="required">*</span></td>
							<td>
								<div id="ipPortFieldDivGroup">

								</div>
								<button id="addIPPortBtn" class="btn btn-primary">Add Row</button>
								<p class="text-danger"><strong>*Note : </strong>Maximum allowed Modbus TCP connection is
									<strong>2</strong>.</p>

							</td>

						</tr>
						<!-- <tr id="modbusTcpIPField">
							<td>10.</td>
							<td>IP Port<span class="required">*</span></td>
							<td><input type="text" name="ip" id="ip" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4">
							</td>

						</tr>
						<tr id="modbusTcpPortField">
							<td>11.</td>
							<td>Port<span class="required">*</span></td>
							<td><input type="number" name="port" id="port" min="1" max="65535"></td>
						</tr> -->
					</table>
			</div>
			<div class="modal-footer">
				<button class="btn btn-success pull-right" type='Submit' name='save' value='save'>Save</button>
				</form>
				<button type="button" class="btn btn-danger pull-left" data-dismiss="modal">Cancel</button>
			</div>

		</div>
	</div>
</div>

<!--------------------Edit Modbus Device ---------------------->
<div class="modal fade" id="modbusDeviceEditModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:150%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Edit Modbus
						Master Settings
						&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">

				<form id="editModbusModalForm" method="get">
					<table class="table table-bordered">
						<tr>
							<td>1.</td>
							<td>Slave Address <span class="required">*</span></td>
							<td>
								<input type="number" name="esadd" min="1" max="255" class="slider form-control"
									id="esadd" required>
							</td>
						</tr>
						<tr>
							<td>2.</td>
							<td>Description<span class="required">*</span></td>
							<td><input type="text" name="edesc" maxlength="20" class="slider form-control" id="edesc"
									required></td>
						</tr>
						<tr>
							<td>3.</td>
							<td>Function Type<span class="required">*</span></td>
							<td>
								<select class="form-control select2" name="eftype" id="eftype"
									onchange="onFunctionTypeChange('eftype','edtype','ellimit','eulimit')" required>
									<option value="">Select</option>
									<?php
									// for ($i = 0; $i < sizeof($sid); $i++) {
									//     echo "<option value='$sid[$i]' > $stype[$i] </option>";
									// }

									foreach ($profileController->mdbus_functionTypeList as $id => $type) {
										echo "<option value='$id' > $type </option>";
									}
									?>
								</select>
							</td>
						</tr>
						<tr>
							<td>4.</td>
							<td>Data Format<span class="required">*</span></td>
							<td>
								<select class="form-control select2" name="edtype" id="edtype" required
									onchange="onDataFormatChange(this.value,'editModbusModalForm')">
									<option value="">Select</option>
									<?php
									// for ($iw = 0; $iw < sizeof($did); $iw++) {
									//     echo "<option value='$did[$iw]' > $dtype[$iw] </option>";
									// }
									foreach ($profileController->mdbus_dataFormatList as $id => $format) {

										echo "<option value='$id' > $format </option>";
									}
									?>
								</select>
							</td>
						</tr>

						<tr>
							<td>5.</td>
							<td>Start Address<span class="required">*</span></td>
							<td><input type="number" name="estartadd" min="1" max="65535" id="estartadd"
									class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>6.</td>
							<td>No. of Points<span class="required">*</span></td>
							<td><input type="number" name="epoint" min="0" max="50" id="epoint"
									class="slider form-control" required></td>
						</tr>
						<tr>
							<td>7.</td>
							<td>value lower limit<span class="required">*</span></td>
							<td><input type="number" name="ellimit" id="ellimit" class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>8.</td>
							<td>value upper limit<span class="required">*</span></td>
							<td><input type="number" name="eulimit" id="eulimit" class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>9.</td>
							<td>Select<span class="required">*</span></td>
							<td>
								<select class="form-control select2" name="connection_type" id="econnection_type"
									onchange="onConnectionTypeChange(this.value,'modbusDeviceEditModal')" required>
									<option value="">Select</option>
									<?php
									// for ($i = 0; $i < sizeof($sid); $i++) {
									//     echo "<option value='$sid[$i]' > $stype[$i] </option>";
									// }

									foreach ($profileController->connection_typeList as $id => $type) {
										echo "<option value='$id' > $type </option>";
									}
									?>
								</select>
							</td>
						</tr>

						<tr id="modbusTcpIPField">
							<td>10.</td>
							<td>IP Settings<span class="required">*</span></td>
							<td>
								<div id="ipPortFieldDivGroup">

								</div>
								<button id="addIPPortBtn" class="btn btn-primary">Add Row</button>
								<p class="text-danger"><strong>*Note : </strong>Maximum allowed Modbus TCP connection is
									<strong>2</strong>.</p>
							</td>

						</tr>
						<!-- <tr id="modbusTcpIPField">
							<td>10.</td>
							<td>IP<span class="required">*</span></td>
							<td><input type="text" name="ip" id="eip" pattern="\d{1,3}\.\d{1,3}\.\d{1,3}\.\d{1,3}" title="IPv4">
							</td>

						</tr>
						<tr id="modbusTcpPortField">
							<td>11.</td>
							<td>Port<span class="required">*</span></td>
							<td><input type="number" name="port" id="eport" min="1" max="65535"></td>
						</tr> -->
					</table>
					<input type='hidden' class='form-control' name='rowid' id="rowid">
			</div>
			<div class="modal-footer">
				<button class="btn btn-success pull-right" type='Submit' name='esave' value='esave'>Save</button>
				</form>
				<button type="button" class="btn btn-danger pull-left" data-dismiss="modal">Cancel</button>
			</div>

		</div>
	</div>
</div>
<!---------------------Edit AI/DI----------------------------->

<div class="modal fade" id="editaidiModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:150%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Edit
						Analog/Digital Input&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="editaidiModalForm" method="post">
					<table class="table table-bordered">
						<tr>
							<td>Channel<span class="required">*</span></td>
							<td>
								<input type="text" name="echannel" id="echannel" class="slider form-control" value=""
									readonly>
							</td>
						</tr>
						<tr>
							<td>Type<span class="required">*</span></td>
							<td>
								<select class="form-control select2" name="etype" id="etype"
									onchange="onChangeAIDIType('etype')">
									<option value="1">1</option>
									<option value="2">2</option>
								</select>
							</td>
						</tr>
						<tr>
							<td>Description</td>
							<td>
								<input type="text" name="edescription" id="edescription" maxlength="20"
									class="slider form-control" value="Analog Input Module" readonly>
							</td>
						</tr>
						<tr>
							<td>value lower limit<span class="required">*</span></td>
							<td><input type="number" name="ellimit" id="eaidillimit" class="slider form-control"
									step="any" required>
							</td>
						</tr>
						<tr>
							<td>value upper limit<span class="required">*</span></td>
							<td><input type="number" name="eulimit" id="eaidiulimit" class="slider form-control"
									step="any" required>
							</td>
						</tr>
					</table>
					<input type='hidden' class='form-control' name='erowid' id="erowid">
			</div>
			<div class="modal-footer">
				<button class="btn btn-success pull-right" type='Submit' name='gpiosave' value='save'>Save</button>
				</form>
				<button type="button" class="btn btn-danger pull-left" data-dismiss="modal"
					aria-label="Close">Cancel</button>
			</div>

		</div>
	</div>
</div>
<!--------------------------Edit GPIO -------------------------------------->

<div class="modal fade" id="editGPIOModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:100%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Edit
						GPIO &nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="editGPIOModalForm" method="post">
					<table class="table table-bordered">
						<tr>
							<td>Channel<span class="required">*</span></td>
							<td>
								<input type="text" name="channel" id="egpiochannel" class="slider form-control" value=""
									readonly>
							</td>
						</tr>
						<tr>
							<td>GPIO No:<span class="required">*</span></td>
							<td><input type="number" name="gpio_no" id="egpiono" class="slider form-control" min="1"
									required>
							</td>
						</tr>
					</table>
					<input type='hidden' class='form-control' name='rowid' id="erowid">
			</div>
			<div class="modal-footer">
				<button class="btn btn-success pull-right" type='Submit' name='save3' value='save'>Save</button>
				</form>
				<button type="button" class="btn btn-danger pull-left" data-dismiss="modal"
					aria-label="Close">Cancel</button>
			</div>

		</div>
	</div>
</div>

<!--------------------------Add map-------------------------------------->
<div class="modal fade" id="addMapModal">
	<div class="modal-dialog modal-dialog-centered" style="width: 85%;">
		<div class="modal-content">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;IEC104
						Slave&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="addMapModalForm" method="post">
					<table class="table table-bordered">
						<!--<tr>
							<td>Card Name <span class="required">*</span></td>
							<td><select  class="form-control select2"  name="cardname" onchange="getcard(this.value)"  >
								<option value="0">AI</option>
								<option value="1">DI</option>
								</select></td>
							</tr>
							<tr>
							<td>Card type <span class="required">*</span></td>
							<td><div id="cardtype"></div></td>
							</tr>-->
						<tr>
							<!--<td>1.</td>-->
							<td>Select Device <span class="required">*</span></td>
							<td>
								<!-- <select class="form-control select2" name="objslavedevice" id="objslavedevice"
									onchange="getslave(this.value);" required> -->
								<select class="form-control select2" name="objslavedevice" id="objslavedevice" required>
									<option value=''> Select </option>

									<?php
									// for ($n = 0; $n < sizeof($aidi_add); $n++) {
									//     echo "<option value='$aidi_add[$n]' > $aidi_add[$n] </option>";
									// }

									// for ($n = 0; $n < sizeof($slave_add); $n++) {
									//     echo "<option value='$slave_add[$n]' > $slave_add[$n] </option>";
									// }

									foreach ($profileController->aidi_unmappedList as $id => $aidiName) {

										echo "<option value='$aidiName' > $aidiName </option>";
									}
									foreach ($profileController->mdbus_unmappedDeviceList as $id => $mdbusDeviceName) {

										echo "<option value='$mdbusDeviceName' > $mdbusDeviceName </option>";
									}

									?>
								</select>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Description</td>
							<td><input type="text" id="objslavedesc" name="objslavedesc" class="slider form-control"
									maxlength="20" required></td>
						</tr>
						<tr id="bitMaskingRow">
							<td>Bit Masking</td>
							<td><input type="checkbox" id="bitMasking" name="bitMasking" checked data-toggle="toggle"
									data-on="Enabled" data-off="Disabled" data-onstyle="success" data-offstyle="danger"
									data-width="100">
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Select Slave type <span class="required">*</span></td>
							<td>
								<!-- <div id="sltypee"></div> -->
								<select class="form-control select2" id="objslavetype" name="objslavetype"
									onchange="getSlaveType(this.value,'#objslavedevice','#objdoubleType','#doubleTypeRow','#objpoint');"
									required>
									<option value=''>Select</option>
									<?php
									foreach ($profileController->asdu_typeList as $id => $asdu_type) {

										echo "<option value='$id' > $asdu_type </option>";
									}
									?>
								</select>
							</td>
						</tr>
						<!--<tr>
							<td>Select Block</td>
							<?php
							for ($l = 0; $l < 4; $l++) {
								echo '<td><input type="checkbox" name="b' . $l . '" id="b' . $l . '"></input></td>';
							}
							?>
							</tr>
							<tr>
							<td>Range</td>
							<td><div id="crange"></div></td>
							</tr>
							<tr>
							<td>Scan Rate(ms)</td>
							<td><input type="text" name="scanrate"  class="slider form-control" required></td>
							</tr>-->
						<tr id="doubleTypeRow">
							<!--<td>1.</td>-->
							<td style="color:red;">Select second digital input point</td>
							<td>
								<select class="form-control select2" name="objdoubleType" id="objdoubleType">
									<option value=''> Select </option>

									<?php
									// for ($n = 0; $n < sizeof($di_add); $n++) {

									//     echo "<option value='$di_add[$n]' > $di_add[$n] </option>";
									// }
									foreach ($profileController->aidi_unmappedList as $id => $aidiName) {
										if (explode("-", $aidiName)[0] === "DI") {
											echo "<option value='$aidiName' > $aidiName </option>";
										}
									}

									?>
								</select>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Address Type</td>
							<td>
								<select class="form-control select2" name="objslaveaddtype" id="objslaveaddtype"
									required>
									<option value="">Select</option>
									<option value="1">Structured</option>
									<option value="0">Unstructured</option>
								</select>
							</td>
						</tr>
						<tr id="structuredBlockAddr">

							<!--<td>1.</td>-->
							<td>Object Address</td>
							<td><input type="number" name="objadd" id="objadd" min="0" max="65535"
									class="slider form-control" required></td>
						</tr>
						<tr id="structuredBlockPonts">
							<!--<td>1.</td>-->
							<td>No. of Points</td>
							<td><input type="number" name="objpoint" id="objpoint" min="0" max="16" value="0"
									class="slider form-control" required></td>
						</tr>
						<tr id="modbusBlockAddr">
							<!--<td>1.</td>-->
							<td>Modbus BitMasking Address</td>
							<td><input type="number" name="modbusAddress" id="modbusAddress" min="0" max="65535"
									class="slider form-control" required></td>
						</tr>
						<tr id="unstructuredBlock" style="display: none;">
							<td>Unstructured</td>
							<td>
								<!-- Modbus-IEC104 Mapping rows -->
								<div id="modbusIEC104AddrMapDiv">
									<div style="display: inline-flex;flex-direction: column;padding: 0px 10px;/* border-right: black; *//* border-right-width: thick; */border-right-style: solid;border-right-width: 2px;">
										<div id="addrMapRow_1" class="form-group" style="display:flex;align-items: center;" data-id="1">
											<div style="padding-right: 10px;">
												<span>1</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_1" name="modbus_p0_1" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_1" name="iec104_1" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="1" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_2" class="form-group" style="display:flex;align-items: center;" data-id="2">
											<div style="padding-right: 10px;">
												<span>2</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_2" name="modbus_p0_2" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_2" name="iec104_2" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="2" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_3" class="form-group" style="display:flex;align-items: center;" data-id="3">
											<div style="padding-right: 10px;">
												<span>3</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_3" name="modbus_p0_3" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_3" name="iec104_3" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="4" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_4" class="form-group" style="display:flex;align-items: center;" data-id="4">
											<div style="padding-right: 10px;">
												<span>4</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_4" name="modbus_p0_4" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_4" name="iec104_4" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="5" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_5" class="form-group" style="display:flex;align-items: center;" data-id="5">
											<div style="padding-right: 10px;">
												<span>5</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_5" name="modbus_p0_5" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_5" name="iec104_5" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="6" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_6" class="form-group" style="display:flex;align-items: center;" data-id="6">
											<div style="padding-right: 10px;">
												<span>6</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_6" name="modbus_p0_6" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_6" name="iec104_6" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="7" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_7" class="form-group" style="display:flex;align-items: center;" data-id="7">
											<div style="padding-right: 10px;">
												<span>7</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_7" name="modbus_p0_7" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_7" name="iec104_7" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="8" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_8" class="form-group" style="display:flex;align-items: center;" data-id="8">
											<div style="padding-right: 10px;">
												<span>8</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_8" name="modbus_p0_8" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_8" name="iec104_8" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="9" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_9" class="form-group" style="display:flex;align-items: center;" data-id="9">
											<div style="padding-right: 10px;">
												<span>9</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_9" name="modbus_p0_9" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_9" name="iec104_9" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div>
												<button id="10" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_1" class="form-group" style="display:flex;align-items: center;" data-id="1">
											<div style="padding-right: 10px;">
												<span>1</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_1" name="modbus_p0_1" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_1" name="iec104_1" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="1" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_2" class="form-group" style="display:flex;align-items: center;" data-id="2">
											<div style="padding-right: 10px;">
												<span>2</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_2" name="modbus_p0_2" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_2" name="iec104_2" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="2" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_3" class="form-group" style="display:flex;align-items: center;" data-id="3">
											<div style="padding-right: 10px;">
												<span>3</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_3" name="modbus_p0_3" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_3" name="iec104_3" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="4" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_4" class="form-group" style="display:flex;align-items: center;" data-id="4">
											<div style="padding-right: 10px;">
												<span>4</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_4" name="modbus_p0_4" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_4" name="iec104_4" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="5" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_5" class="form-group" style="display:flex;align-items: center;" data-id="5">
											<div style="padding-right: 10px;">
												<span>5</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_5" name="modbus_p0_5" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_5" name="iec104_5" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="6" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_6" class="form-group" style="display:flex;align-items: center;" data-id="6">
											<div style="padding-right: 10px;">
												<span>6</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_6" name="modbus_p0_6" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_6" name="iec104_6" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="7" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_7" class="form-group" style="display:flex;align-items: center;" data-id="7">
											<div style="padding-right: 10px;">
												<span>7</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_7" name="modbus_p0_7" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_7" name="iec104_7" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="8" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_8" class="form-group" style="display:flex;align-items: center;" data-id="8">
											<div style="padding-right: 10px;">
												<span>8</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_8" name="modbus_p0_8" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_8" name="iec104_8" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="9" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_9" class="form-group" style="display:flex;align-items: center;" data-id="9">
											<div style="padding-right: 10px;">
												<span>9</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_9" name="modbus_p0_9" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_9" name="iec104_9" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div>
												<button id="10" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
									</div>
									<div style="display: inline-flex;flex-direction: column;padding: 0px 10px;/* border-right: black; *//* border-right-width: thick; */border-right-style: solid;border-right-width: 2px;">
										<div id="addrMapRow_1" class="form-group" style="display:flex;align-items: center;" data-id="1">
											<div style="padding-right: 10px;">
												<span>1</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_1" name="modbus_p0_1" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_1" name="iec104_1" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="1" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_2" class="form-group" style="display:flex;align-items: center;" data-id="2">
											<div style="padding-right: 10px;">
												<span>2</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_2" name="modbus_p0_2" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_2" name="iec104_2" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="2" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_3" class="form-group" style="display:flex;align-items: center;" data-id="3">
											<div style="padding-right: 10px;">
												<span>3</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_3" name="modbus_p0_3" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_3" name="iec104_3" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="4" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_4" class="form-group" style="display:flex;align-items: center;" data-id="4">
											<div style="padding-right: 10px;">
												<span>4</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_4" name="modbus_p0_4" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_4" name="iec104_4" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="5" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_5" class="form-group" style="display:flex;align-items: center;" data-id="5">
											<div style="padding-right: 10px;">
												<span>5</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_5" name="modbus_p0_5" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_5" name="iec104_5" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="6" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_6" class="form-group" style="display:flex;align-items: center;" data-id="6">
											<div style="padding-right: 10px;">
												<span>6</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_6" name="modbus_p0_6" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_6" name="iec104_6" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="7" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_7" class="form-group" style="display:flex;align-items: center;" data-id="7">
											<div style="padding-right: 10px;">
												<span>7</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_7" name="modbus_p0_7" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_7" name="iec104_7" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="8" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_8" class="form-group" style="display:flex;align-items: center;" data-id="8">
											<div style="padding-right: 10px;">
												<span>8</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_8" name="modbus_p0_8" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_8" name="iec104_8" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="9" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_9" class="form-group" style="display:flex;align-items: center;" data-id="9">
											<div style="padding-right: 10px;">
												<span>9</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_9" name="modbus_p0_9" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_9" name="iec104_9" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div>
												<button id="10" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_1" class="form-group" style="display:flex;align-items: center;" data-id="1">
											<div style="padding-right: 10px;">
												<span>1</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_1" name="modbus_p0_1" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_1" name="iec104_1" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="1" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_2" class="form-group" style="display:flex;align-items: center;" data-id="2">
											<div style="padding-right: 10px;">
												<span>2</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_2" name="modbus_p0_2" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_2" name="iec104_2" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="2" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_3" class="form-group" style="display:flex;align-items: center;" data-id="3">
											<div style="padding-right: 10px;">
												<span>3</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_3" name="modbus_p0_3" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_3" name="iec104_3" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="4" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_4" class="form-group" style="display:flex;align-items: center;" data-id="4">
											<div style="padding-right: 10px;">
												<span>4</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_4" name="modbus_p0_4" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_4" name="iec104_4" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="5" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_5" class="form-group" style="display:flex;align-items: center;" data-id="5">
											<div style="padding-right: 10px;">
												<span>5</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_5" name="modbus_p0_5" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_5" name="iec104_5" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="6" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_6" class="form-group" style="display:flex;align-items: center;" data-id="6">
											<div style="padding-right: 10px;">
												<span>6</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_6" name="modbus_p0_6" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_6" name="iec104_6" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="7" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_7" class="form-group" style="display:flex;align-items: center;" data-id="7">
											<div style="padding-right: 10px;">
												<span>7</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_7" name="modbus_p0_7" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_7" name="iec104_7" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="8" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_8" class="form-group" style="display:flex;align-items: center;" data-id="8">
											<div style="padding-right: 10px;">
												<span>8</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_8" name="modbus_p0_8" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_8" name="iec104_8" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="9" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_9" class="form-group" style="display:flex;align-items: center;" data-id="9">
											<div style="padding-right: 10px;">
												<span>9</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_9" name="modbus_p0_9" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_9" name="iec104_9" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div>
												<button id="10" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
									</div>
									<div style="display: inline-flex;flex-direction: column;padding: 0px 10px;/* border-right: black; *//* border-right-width: thick; */border-right-style: solid;border-right-width: 2px;">
										<div id="addrMapRow_1" class="form-group" style="display:flex;align-items: center;" data-id="1">
											<div style="padding-right: 10px;">
												<span>1</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_1" name="modbus_p0_1" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_1" name="iec104_1" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="1" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_2" class="form-group" style="display:flex;align-items: center;" data-id="2">
											<div style="padding-right: 10px;">
												<span>2</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_2" name="modbus_p0_2" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_2" name="iec104_2" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="2" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_3" class="form-group" style="display:flex;align-items: center;" data-id="3">
											<div style="padding-right: 10px;">
												<span>3</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_3" name="modbus_p0_3" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_3" name="iec104_3" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="4" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_4" class="form-group" style="display:flex;align-items: center;" data-id="4">
											<div style="padding-right: 10px;">
												<span>4</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_4" name="modbus_p0_4" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_4" name="iec104_4" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="5" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_5" class="form-group" style="display:flex;align-items: center;" data-id="5">
											<div style="padding-right: 10px;">
												<span>5</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_5" name="modbus_p0_5" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_5" name="iec104_5" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="6" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_6" class="form-group" style="display:flex;align-items: center;" data-id="6">
											<div style="padding-right: 10px;">
												<span>6</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_6" name="modbus_p0_6" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_6" name="iec104_6" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="7" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_7" class="form-group" style="display:flex;align-items: center;" data-id="7">
											<div style="padding-right: 10px;">
												<span>7</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_7" name="modbus_p0_7" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_7" name="iec104_7" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="8" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_8" class="form-group" style="display:flex;align-items: center;" data-id="8">
											<div style="padding-right: 10px;">
												<span>8</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_8" name="modbus_p0_8" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_8" name="iec104_8" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="9" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_9" class="form-group" style="display:flex;align-items: center;" data-id="9">
											<div style="padding-right: 10px;">
												<span>9</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_9" name="modbus_p0_9" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_9" name="iec104_9" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div>
												<button id="10" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_1" class="form-group" style="display:flex;align-items: center;" data-id="1">
											<div style="padding-right: 10px;">
												<span>1</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_1" name="modbus_p0_1" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_1" name="iec104_1" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="1" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_2" class="form-group" style="display:flex;align-items: center;" data-id="2">
											<div style="padding-right: 10px;">
												<span>2</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_2" name="modbus_p0_2" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_2" name="iec104_2" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="2" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_3" class="form-group" style="display:flex;align-items: center;" data-id="3">
											<div style="padding-right: 10px;">
												<span>3</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_3" name="modbus_p0_3" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_3" name="iec104_3" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="4" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_4" class="form-group" style="display:flex;align-items: center;" data-id="4">
											<div style="padding-right: 10px;">
												<span>4</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_4" name="modbus_p0_4" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_4" name="iec104_4" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="5" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_5" class="form-group" style="display:flex;align-items: center;" data-id="5">
											<div style="padding-right: 10px;">
												<span>5</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_5" name="modbus_p0_5" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_5" name="iec104_5" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="6" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_6" class="form-group" style="display:flex;align-items: center;" data-id="6">
											<div style="padding-right: 10px;">
												<span>6</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_6" name="modbus_p0_6" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_6" name="iec104_6" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="7" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_7" class="form-group" style="display:flex;align-items: center;" data-id="7">
											<div style="padding-right: 10px;">
												<span>7</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_7" name="modbus_p0_7" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_7" name="iec104_7" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="8" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_8" class="form-group" style="display:flex;align-items: center;" data-id="8">
											<div style="padding-right: 10px;">
												<span>8</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_8" name="modbus_p0_8" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_8" name="iec104_8" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="9" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_9" class="form-group" style="display:flex;align-items: center;" data-id="9">
											<div style="padding-right: 10px;">
												<span>9</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_9" name="modbus_p0_9" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_9" name="iec104_9" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div>
												<button id="10" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
									</div>
									<div style="display: inline-flex;flex-direction: column;padding: 0px 10px;/* border-right: black; *//* border-right-width: thick; */border-right-style: solid;border-right-width: 2px;">
										<div id="addrMapRow_1" class="form-group" style="display:flex;align-items: center;" data-id="1">
											<div style="padding-right: 10px;">
												<span>1</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_1" name="modbus_p0_1" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_1" name="iec104_1" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="1" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_2" class="form-group" style="display:flex;align-items: center;" data-id="2">
											<div style="padding-right: 10px;">
												<span>2</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_2" name="modbus_p0_2" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_2" name="iec104_2" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="2" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_3" class="form-group" style="display:flex;align-items: center;" data-id="3">
											<div style="padding-right: 10px;">
												<span>3</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_3" name="modbus_p0_3" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_3" name="iec104_3" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="4" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_4" class="form-group" style="display:flex;align-items: center;" data-id="4">
											<div style="padding-right: 10px;">
												<span>4</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_4" name="modbus_p0_4" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_4" name="iec104_4" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="5" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_5" class="form-group" style="display:flex;align-items: center;" data-id="5">
											<div style="padding-right: 10px;">
												<span>5</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_5" name="modbus_p0_5" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_5" name="iec104_5" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="6" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_6" class="form-group" style="display:flex;align-items: center;" data-id="6">
											<div style="padding-right: 10px;">
												<span>6</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_6" name="modbus_p0_6" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_6" name="iec104_6" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="7" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_7" class="form-group" style="display:flex;align-items: center;" data-id="7">
											<div style="padding-right: 10px;">
												<span>7</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_7" name="modbus_p0_7" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_7" name="iec104_7" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="8" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_8" class="form-group" style="display:flex;align-items: center;" data-id="8">
											<div style="padding-right: 10px;">
												<span>8</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_8" name="modbus_p0_8" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_8" name="iec104_8" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="9" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_9" class="form-group" style="display:flex;align-items: center;" data-id="9">
											<div style="padding-right: 10px;">
												<span>9</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_9" name="modbus_p0_9" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_9" name="iec104_9" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div>
												<button id="10" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_1" class="form-group" style="display:flex;align-items: center;" data-id="1">
											<div style="padding-right: 10px;">
												<span>1</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_1" name="modbus_p0_1" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_1" name="iec104_1" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="1" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_2" class="form-group" style="display:flex;align-items: center;" data-id="2">
											<div style="padding-right: 10px;">
												<span>2</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_2" name="modbus_p0_2" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_2" name="iec104_2" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="2" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_3" class="form-group" style="display:flex;align-items: center;" data-id="3">
											<div style="padding-right: 10px;">
												<span>3</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_3" name="modbus_p0_3" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_3" name="iec104_3" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="4" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_4" class="form-group" style="display:flex;align-items: center;" data-id="4">
											<div style="padding-right: 10px;">
												<span>4</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_4" name="modbus_p0_4" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_4" name="iec104_4" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="5" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_5" class="form-group" style="display:flex;align-items: center;" data-id="5">
											<div style="padding-right: 10px;">
												<span>5</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_5" name="modbus_p0_5" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_5" name="iec104_5" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="6" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_6" class="form-group" style="display:flex;align-items: center;" data-id="6">
											<div style="padding-right: 10px;">
												<span>6</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_6" name="modbus_p0_6" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_6" name="iec104_6" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="7" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_7" class="form-group" style="display:flex;align-items: center;" data-id="7">
											<div style="padding-right: 10px;">
												<span>7</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_7" name="modbus_p0_7" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_7" name="iec104_7" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="8" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_8" class="form-group" style="display:flex;align-items: center;" data-id="8">
											<div style="padding-right: 10px;">
												<span>8</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_8" name="modbus_p0_8" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_8" name="iec104_8" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div style="flex-direction: column-reverse;">
												<button id="9" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
										<div id="addrMapRow_9" class="form-group" style="display:flex;align-items: center;" data-id="9">
											<div style="padding-right: 10px;">
												<span>9</span>
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="modbus_p0_9" name="modbus_p0_9" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required="">
											</div>
											<div style="padding-right: 10px;">
												<input type="number" id="iec104_9" name="iec104_9" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required="">
											</div>
											<div>
												<button id="10" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
											</div>
										</div>
									</div>
									
									 
								</div>
								<button id="addModbusIEC104AddrBtn" class="btn btn-primary">Add Row</button>
							</td>
						</tr>

						<tr>
							<!--<td>1.</td>-->
							<td>Value Lower Limit</td>
							<td>
								<input type="number" name="objlower" id="objlower" value="0" class="slider form-control"
									required>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Value Upper Limit</td>
							<td>
								<input type="number" name="objupper" id="objupper" value="0" class="slider form-control"
									required>

							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Group</td>
							<td>
								<select class="form-control select2" name="objgroup" id="objgroup">
									<option value="0">0</option>
									<?php
									for ($n2 = 1; $n2 < 17; $n2++) {
										echo "<option value='$n2' > $n2 </option>";
									}
									?>
								</select>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Periodic Intervel</td>
							<td>
								<select class="form-control select2" name="objperiodic" id="objperiodic">
									<option value="0">No periodic</option>
									<option value="1">Periodic 1</option>
								</select>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Percentage of Change(%)</td>
							<td>
								<input type="number" name="objpercentage" id="objpercentage" class="slider form-control"
									min="0" max="100" step="any" required>

							</td>
						</tr>
						<!-- <tr>
							<td>Short pulse time(ms)</td>
							<td>
								<input type="number" name="objshort" id="objshort" value="3000" class="slider form-control" readonly>

							</td>
						</tr>
						<tr>
							<td>Long pulse time(ms)</td>
							<td>
								<input type="number" name="objlong" id="objlong" value="5000" class="slider form-control" readonly>

							</td>
						</tr> -->
						<tr>
							<td>Spontaneous Event Log</td>
							<td>
								<input type="checkbox" name="event_log" id="objEventLog" data-toggle="toggle"
									data-onstyle="success" data-offstyle="danger">
								<p class="text-danger"><strong>*Note : </strong>Setting <strong>ON</strong> will enable
									spontaneous data storing, <strong>OFF</strong> will disable spontaneous data storing
									even if client is connected or disconnected.</p>
							</td>
						</tr>
					</table>
			</div>
			<div class="modal-footer">
				<button class="btn btn-success pull-right" type='Submit' name='msave' value='msave'>Save</button>
				</form>
				<button type="button" class="btn btn-danger pull-left" data-dismiss="modal">Cancel</button>
			</div>

		</div>
	</div>
</div>


<!----------------------edit map---------------------------->
<div class="modal fade" id="editMapModal">
	<div class="modal-dialog modal-xl">
		<div class="modal-content">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;IEC104
						Slave&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="editMapModalForm" method="post">
					<table class="table table-bordered">
						<!--<tr>
							<td>Card Name <span class="required">*</span></td>
							<td><select  class="form-control select2"  name="ecardname" id="ecardname" onchange="getcard1(this.value)"  >
								<option value="0">AI</option>
								<option value="1">DI</option>
								</select></td>
							</tr>
							<tr>
							<td>Card type <span class="required">*</span></td>
							<td><div id="ecardtype"></div></td>
							</tr>-->
						<tr>
							<!--<td>1.</td>-->
							<td>Select Device <span class="required">*</span></td>
							<td>
								<input type="text" name="eslavedevice" id="eslavedevice" class="slider form-control"
									readonly>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Description</td>
							<td><input type="text" name="eslavedesc" id="eslavedesc" maxlength="20"
									class="slider form-control" required></td>
						</tr>
						<tr id="bitMaskingRow">
							<td>Bit Masking</td>
							<td><input type="checkbox" id="bitMasking" name="bitMasking" checked data-toggle="toggle"
									data-on="Enabled" data-off="Disabled" data-onstyle="success" data-offstyle="danger"
									data-width="100">
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Select Slave type <span class="required">*</span></td>
							<td>
								<!-- <div id="esltypee"></div> -->
								<select class="form-control select2" name="eslavetype" id="eslavetype"
									onchange="getSlaveType(this.value,'#eslavedevice','#edoubleType','#edoubleTypeRow','#enopoints');"
									required>
									<option value="">Select</option>
									<?php
									// for ($n12 = 0; $n12 < sizeof($slaveid); $n12++) {

									//     echo "<option value='$slaveid[$n12]' > $slavetype[$n12] </option>";
									// }

									foreach ($profileController->asdu_typeList as $id => $asdu_type) {

										echo "<option value='$id' > $asdu_type </option>";
									}
									?>
								</select>
							</td>
						</tr>
						<!--<tr>
							<td>Select Block</td>
							<?php
							for ($l1 = 0; $l1 < 4; $l1++) {
								echo '<td><input type="checkbox" name="eb' . $l1 . '" id="eb' . $l1 . '"></input></td>';
							}
							//<td><input type='checkbox' ></input></td>
							?>
							</tr>
							<tr>
							<td>Range</td>
							<td><div id="ecardrange"></div></td>
							</tr>
							<tr>
							<td>Scan Rate(ms)</td>
							<td><input type="text" name="escanrate" id="escanrate"  class="slider form-control" required></td>
							</tr>-->
						<tr id="edoubleTypeRow">
							<!--<td>1.</td>-->
							<td style="color:red;">Select second digital input point</td>
							<td>
								<select class="form-control select2" name="edoubleType" id="edoubleType">
									<option value=''> Select </option>

									<?php
									// for ($n = 0; $n < sizeof($di_add); $n++) {

									//     echo "<option value='$di_add[$n]' > $di_add[$n] </option>";
									// }

									foreach ($profileController->aidi_unmappedList as $id => $aidiName) {
										if (explode("-", $aidiName)[0] === "DI") {
											echo "<option value='$id' > $aidiName </option>";
										}
									}
									?>
								</select>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Address Type</td>
							<td>
								<select class="form-control select2" name="eslaveadd" id="eslaveadd">
									<option value="">Select</option>
									<option value="1">Structured</option>
									<option value="0">Unstructured</option>
								</select>
							</td>
						</tr>
						<tr id="structuredBlockAddr">
							<!--<td>1.</td>-->
							<td>Object Address</td>
							<td><input type="number" name="eobjectadd" id="eobjectadd" min="0" max="65535"
									class="slider form-control" required></td>
						</tr>
						<tr id="structuredBlockPonts">
							<!--<td>1.</td>-->
							<td>No. of Points</td>
							<td><input type="number" name="enopoints" min="0" max="20" id="enopoints"
									class="slider form-control" required></td>
						</tr>
						<tr id="modbusBlockAddr">
							<!--<td>1.</td>-->
							<td>Modbus BitMasking Address</td>
							<td><input type="number" name="modbusAddress" id="modbusAddress" min="0" max="65535"
									class="slider form-control" required></td>
						</tr>
						<tr id="unstructuredBlock" style="display: none;">
							<td>Unstructured</td>


							<!-- Modbus-IEC104 Mapping rows -->
							<td>
								<div id="modbusIEC104AddrMapDiv">
								</div>
								<button id="addModbusIEC104AddrBtn" class="btn btn-primary">Add Row</button>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Value Lower Limit</td>
							<td>
								<!-- <div id="elower"></div> -->
								<input type="number" name="elower" id="elower" class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Value Upper Limit</td>
							<td>
								<!-- <div id="eupper"></div> -->
								<input type="number" name="eupper" id="eupper" class="slider form-control" required>

							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Group</td>
							<td>
								<select class="form-control select2" name="egroup" id="egroup">
									<option value="0">0</option>
									<?php
									for ($n21 = 1; $n21 < 17; $n21++) {
										echo "<option value='$n21' > $n21 </option>";
									}
									?>
								</select>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Periodic Intervel</td>
							<td>
								<select class="form-control select2" name="eperiodic" id="eperiodic">
									<option value="0">No periodic</option>
									<option value="1">Periodic 1</option>


								</select>
							</td>
						</tr>
						<tr>
							<!--<td>1.</td>-->
							<td>Percentage of Change(%)</td>
							<td>
								<!-- <div id="epercentage"></div> -->
								<input type="number" name="epercentage" id="epercentage" class="slider form-control"
									min="0" max="100" step="any" required>

							</td>
						</tr>
						<!-- <tr>
							<td>Short pulse time(ms)</td>
							<td>
								<input type="number" name="eshort" id="eshort" value="3000" class="slider form-control" required>

							</td>
						</tr>
						<tr>
							<td>Long pulse time(ms)</td>
							<td>
								<input type="number" name="elong" id="elong" value="5000" class="slider form-control" required>

							</td>
						</tr> -->
						<tr>
							<td>Spontaneous Event Log</td>
							<td>
								<input type="checkbox" name="event_log" id="eobjEventLog" data-toggle="toggle"
									data-onstyle="success" data-offstyle="danger">
								<p class="text-danger"><strong>*Note : </strong>Setting <strong>ON</strong> will enable
									spontaneous data storing, <strong>OFF</strong> will disable spontaneous data storing
									even if client is connected or disconnected.</p>
							</td>
						</tr>
					</table>
					<input type='hidden' class='form-control' name='mapid' id="mapid">
			</div>
			<div class="modal-footer">
				<button class="btn btn-success pull-right" type='Submit' name='mesave' value='mesave'>Save</button>
				</form>
				<button type="button" class="btn btn-danger pull-left" data-dismiss="modal">Cancel</button>
			</div>

		</div>
	</div>
</div>