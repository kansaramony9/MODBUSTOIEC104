<?php
$th2 = "<tr>
	<th>srno</th>
	<th>Device</th>
	<th>Map Id</th>
	<th>Description</th>
	<th>ASDU Type</th>
	<th>Address Type</th>
	<!-- <th>Object Address</th> -->
	<th>No of Point</th>
	<th>Common ASDU</th>
	<th>Value Lower Limit</th>
	<th>Value Upper Limit</th>
	<th>Group</th>
	<th>Percentage of Change</th>
	<th>Interval</th>
	<th>Event Log Status</th>
<th>Action</th>
</tr>";

$tr2 = "<tr>";
$r = 1;

if (empty($deviceList)) {
	$tr2 = '';
}

$periodicListArray = ["None", "Periodic / Cyclic","Background Scan"];
$addressTypeArray = ["Unstructured","Structured"];
// while ($r7 = $iec104MappedDeviceList->fetchArray(SQLITE3_ASSOC)) {
foreach ($iec104MappedDeviceList as $mapid => $r7) {
	$eventLogStatus = "Disabled";
	if ($r7['event_log']) {
		$eventLogStatus = "Enabled";
	}
	$tr2 .= "<td>" . $r . "</td>
			<td>" . $r7['device'] . "</td>
			<td>" . $r7['mapid'] . "</td>
			<td>" . $r7['description'] . "</td>
			<td>" . $asdu_types[$r7['slave_type']] . "</td>
			<td>" . $addressTypeArray[$r7['address_type']] . "</td>
			<!-- <td>" . $r7['object_address'] . "</td>  -->
			<td>" . $r7['points'] . "</td>
			<td>" . $r7['common_asdu'] . "</td>
			<td>" . $r7['lower_limit'] . "</td>
			<td>" . $r7['upper_limit'] . "</td>
			<td>" . $r7['group_id'] . "</td>
			<td>" . $r7['percentage'] . "</td>
			<td>" . $periodicListArray[(int) $r7['periodic_level']] . "</td>
			<td>" . $eventLogStatus . "</td>
			
			<td>
				<a  title='Edit' data-toggle='modal' data-target='#editMapModal' data-keyboard='false'  style='cursor: pointer;' onclick='getMapDetails(\"" . $r7['mapid'] . "\")' >
					<i class='fa fa-edit'>
				</i></a>&nbsp;&nbsp;
				<a title='Delete'  style='cursor: pointer;' onclick='deleteMapping(\"" . $r7['mapid'] . "\",\"" . $r7['device'] . "\")' >
					<i class='fa fa-trash-o' ></i>
				</a>
			</td>";
	$tr2 .= "</tr>";
	$r++;
}
$tblView = "<table id='example3' class='table table-bordered table-striped'
												width='100%'>
												<thead>$th2</thead>
												<tbody>$tr2</tbody>
											</table>";
