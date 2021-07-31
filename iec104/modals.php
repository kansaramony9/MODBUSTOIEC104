<!-- Add Model  -->
<div class="modal fade" id="modelAddModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:150%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Add Model
						&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="addModelModalForm" method="get">
					<table class="table table-bordered">
					
					
						<tr>
							<td>1.</td>
							<td>Model No<span class="required">*</span></td>
							<td><input type="text" name="name" id="mName" 
									class="slider form-control" required>
							</td>
						</tr>
						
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

<!-- Edit Model -->
<div class="modal fade" id="modelEditModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:150%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Edit Model
						&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="editModelModalForm">
					<table class="table table-bordered">
					
					
						<tr>
							<td>1.</td>
							<td>Model No<span class="required">*</span></td>
							<td><input type="text" name="name" id="emName" 
									class="slider form-control" required>
							</td>
						</tr>
					<input type='hidden' class='form-control' name='id' id="editModelid">
						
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

<!-- Add model modbus configuration -->
<div class="modal fade" id="modelModbusAddModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:150%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Add Model
						Device&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="addModelModbusModalForm" method="get">
					<table class="table table-bordered">
					
						<tr>
							<td>1.</td>
							<td>Select Model No<span class="required">*</span></td>
							<td>
								<select class="form-control" id="mmModelNo" name="model_details_id"
									 required>
									<option value="">Select</option>
																			<?php
										// for ($i = 0; $i < sizeof($); $i++) {
										//     echo "<option value='$sid[$i]' > $stype[$i] </option>";
										// }

									// foreach ($modelConfigController->mdbus_functionTypeList as $id => $type) {
									// 	echo "<option value='$id' > $type </option>";

									// }
									?>
								</select>
							</td>
						</tr>
						<tr>
							<td>2.</td>
							<td>Function Type<span class="required">*</span></td>
							<td>
								<select class="form-control" id="mmftype" name="function_code"
									 required>
									<option value="">Select</option>
									<?php
							// for ($i = 0; $i < sizeof($); $i++) {
							//     echo "<option value='$sid[$i]' > $stype[$i] </option>";
							// }

									foreach ($modelConfigController->mdbus_functionTypeList as $id => $type) {
										echo "<option value='$id' > $type </option>";

									}
									?>
								</select>
							</td>
						</tr>
						<tr>
							<td>3.</td>
							<td>Data Format<span class="required">*</span></td>
							<td>
								<select class="form-control" id="mmdtype" name="data_format" required>
									<option value="">Select</option>
									<?php
										// for ($iw = 0; $iw < sizeof($did); $iw++) {

										//     echo "<option value='$did[$iw]' > $dtype[$iw] </option>";

										// }
										foreach ($modelConfigController->mdbus_dataFormatList as $id => $format) {

											echo "<option value='$id' > $format </option>";

										}
										?>
								</select>
							</td>
						</tr>

						<tr>
							<td>4.</td>
							<td>Start Address<span class="required">*</span></td>
							<td><input type="number" name="startadd" id="mmsadd" min="1" max="65535"
									class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>5.</td>
							<td>No. of Points<span class="required">*</span></td>
							<td><input type="number" name="points" id="mmpoints" min="0" max="50"
									class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>6.</td>
							<td>No. of Parameters<span class="required">*</span></td>
							<td>
							<select class="form-control select2 select2-hidden-accessible" multiple="multiple" name="parameter_type" id="mmPtype" data-placeholder="Select" style="width: 100%;" >
									<option value="">Select</option>
									<?php
									
										foreach ($modelConfigController->parameterList as $id => $format) {

											echo "<option value='$id' > $format </option>";

										}
										?>
							</select>
							</td>
						</tr>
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

<!-- Edit Modbus Model configuration modal -->
<div class="modal fade" id="modelModbusEditModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:150%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Edit Model
						Modbus Config&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="editModelModbusModalForm" method="get">

					<table class="table table-bordered">
					
						<tr>
							<td>1.</td>
							<td>Model Id<span class="required">*</span></td>
							<td><input type="text" name="model_details_id" id="emmModelNo" 
									class="slider form-control" readonly>
							</td>
						</tr>
						
						<tr>
							<td>2.</td>
							<td>Function Type<span class="required">*</span></td>
							<td>
								<select class="form-control" id="emmftype" name="function_code"
									 required>
									<option value="">Select</option>
									<?php
							// for ($i = 0; $i < sizeof($); $i++) {
							//     echo "<option value='$sid[$i]' > $stype[$i] </option>";
							// }

									foreach ($modelConfigController->mdbus_functionTypeList as $id => $type) {
										echo "<option value='$id' > $type </option>";

									}
									?>
								</select>
							</td>
						</tr>
						<tr>
							<td>3.</td>
							<td>Data Format<span class="required">*</span></td>
							<td>
								<select class="form-control" id="emmdtype" name="data_format" required>
									<option value="">Select</option>
									<?php
										
										foreach ($modelConfigController->mdbus_dataFormatList as $id => $format) {

											echo "<option value='$id' > $format </option>";

										}
										?>
								</select>
							</td>
						</tr>

						<tr>
							<td>4.</td>
							<td>Start Address<span class="required">*</span></td>
							<td><input type="number" name="startadd" id="emmsadd" min="1" max="65535"
									class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>5.</td>
							<td>No. of Points<span class="required">*</span></td>
							<td><input type="number" name="points" id="emmpoints" min="0" max="50"
									class="slider form-control" required>
							</td>
						</tr>
						<tr>
							<td>6.</td>
							<td>No. of Parameters<span class="required">*</span></td>
							<td>
							<select class="form-control select2 select2-hidden-accessible" multiple="multiple" name="parameter_type" id="emmPtype" data-placeholder="Select" style="width: 100%;" >
									<option value="">Select</option>
									<?php
									
										foreach ($modelConfigController->parameterList as $id => $format) {

											echo "<option value='$id'> $format </option>";

										}
										?>
							</select>
							</td>
						</tr>
					</table>
					<input type='hidden' class='form-control' name='id' id="editModelModbusid">

			</div>
			<div class="modal-footer">
				<button class="btn btn-success pull-right" type='Submit' name='save' value='save'>Save</button>
				</form>
				<button type="button" class="btn btn-danger pull-left" data-dismiss="modal">Cancel</button>
			</div>

		</div>
	</div>
</div>

<!-- Edit Model Slave Config-->
<div class="modal fade" id="modelSlaveEditModal">
	<div class="modal-dialog">
		<div class="modal-content" style="width:150%;">
			<div class="modal-header">
				<button type="button" class="close" data-dismiss="modal" aria-label="Close">
					<span aria-hidden="true">&times;</span>
				</button>
				<h4 class="modal-title"><span style="background:green;color:white;">&nbsp;Add Model
						&nbsp;&nbsp;</span></h4>
			</div>
			<div class="modal-body">
				<form id="editModelSlaveModalForm" method="get">
					<table class="table table-bordered">
					
					
						<tr>
							<td>1.</td>
							<td>Model No<span class="required">*</span></td>
							<td><input type="text" name="name" id="emcModelName" 
									class="slider form-control" readonly>
							</td>
						</tr>
						<tr>
							<td>2.</td>
							<td>Slave Id<span class="required">*</span></td>
							<td><input type="text" name="sid" id="emcSlaveId" 
									class="slider form-control" required>
							</td>
						</tr>
						
					</table>

					<input type='hidden' class='form-control' name='model_details_id' id="emcModelNo">

			</div>
			<div class="modal-footer">
				<button class="btn btn-success pull-right" type='Submit' name='save' value='save'>Save</button>
				</form>
				<button type="button" class="btn btn-danger pull-left" data-dismiss="modal">Cancel</button>
			</div>

		</div>
	</div>
</div>