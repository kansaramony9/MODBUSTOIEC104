$.fn.dataTable.ext.errMode = 'none'
let INTERVAL_ID = null
function redBadge(str) {
    return `<span class="badge" style="color: #fff;background-color: #dc3545;">${str}</span>`
}
function greenBadge(str) {
    return `<span class="badge" style="color: #fff;background-color: #28a745;">${str}</span>`
}

function initializeTable(tableID, tableData) {
    var dataset = new Array()
    showData = Object.keys(tableData).map(value => {
        row = tableData[value]
        var startAddress, nodeAddress, value, totalReg

        if (tableID.includes('modbus')) {
            nodeAddress = row.rowid
            startAddress = row.sadd
            totalReg = row.data_format > 2 ? row.len / 2 : row.len
        } else {
            nodeAddress = row.device
            startAddress = row.object_address
            totalReg = row.points
        }
        value = 0

        nodes = Array.from(
            {
                length: totalReg,
            },
            () => [nodeAddress, startAddress++, value]
        )

        dataset = [...dataset, ...nodes] //merges two array
    })
    // console.log(tableID)
    // console.log(dataset)

    setDatatableProperty(tableID, dataset)
    //$('#' + id).DataTable({ data: [] })
}

//initialize modbus and iec104 table
function setDatatableProperty(id, dataset) {
    var tbody = $('#' + id + ' tbody')

    //console.log(dataset);

    dataset.length === 0
        ? $('#' + id).DataTable({
              data: [],
          })
        : $('#' + id).DataTable({
              data: dataset,
              columns: [
                  {
                      title: 'Row Id',
                  },
                  {
                      title: 'Address',
                  },
                  {
                      title: 'Value',
                  },
              ],
          })
}

//ajax call to get data from text file and updates to table at specific interval
function updateTableUsingTxt(tableID, colID, sqlData = null) {
    var table = $('#' + tableID).DataTable()
    //table.destroy();
    // $(table.column(2).nodes()).fadeIn("fast");
    console.log(sqlData)
    console.log(table.column(colID).data().unique())
    table
        .column(colID)
        .data()
        .unique()
        .map((nodeAddress, index) => {
            //fire ajax call for particular node address to get data from .txt file

            ;(fileName = tableID.includes('modbus')
                ? 'id' + nodeAddress
                : sqlData[nodeAddress].object_address),
                console.log(fileName)

            //test

            //test ends
            $.ajax({
                url: 'data_text/' + fileName + '.txt',
                success: function (result) {
                    // alert(result)
                    if (result === 'fail') {
                        return
                    }

                    var resultArrayIndex = 0
                    console.log(`node address:: ${nodeAddress}`)
                    console.log(result)

                    resultArray = result.toLowerCase().includes('error')
                        ? ''
                        : result.split(',')

                    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
                        var data = this.data()
                        // console.log(data[colID])
                        var value = data[colID]
                        if (data[colID] === nodeAddress) {
                            //console.log(rowIdx + "," + value + "," + nodeAddress)

                            table
                                .cell({
                                    row: rowIdx,
                                    column: 2,
                                })
                                .data(
                                    resultArray === ''
                                        ? 'null'
                                        : resultArray[resultArrayIndex++]
                                    // resultArray === ''
                                    //     ? 'null'
                                    //     : parseFloat(
                                    //           resultArray[resultArrayIndex++]
                                    //       ).toFixed(5)
                                ).draw
                        }
                    }).draw
                },
            })
        })
    /* 
   *Old code getting data from text file using php by ajax calling 
  table
        .column(colID)
        .data()
        .unique()
        .map(nodeAddress => {
            //fire ajax call for particular node address to get data from .txt file
            $.ajax({
                method: 'post',
                data: {
                    ajaxTrafficMonitor: 'getDataToMonitor',
                    id: tableID.includes('modbus')
                        ? 'id' + nodeAddress
                        : nodeAddress,
                },
                success: function (result) {
                    // alert(result)
                    if (result === 'fail') {
                        return
                    }

                    var resultArrayIndex = 0
                    console.log(`node address:: ${nodeAddress}`)
                    console.log(result)

                    resultArray = result.toLowerCase().includes('error')
                        ? ''
                        : result.split(',')

                    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
                        var data = this.data()
                        // console.log(data[colID])
                        var value = data[colID]
                        if (data[colID] === nodeAddress) {
                            //console.log(rowIdx + "," + value + "," + nodeAddress)

                            table
                                .cell({
                                    row: rowIdx,
                                    column: 2,
                                })
                                .data(
                                    resultArray === ''
                                        ? 'null'
                                        : resultArray[resultArrayIndex++]
                                ).draw
                        }
                    }).draw
                },
            })
        })
*/
    //$(table.column(2).nodes()).fadeOut('fast')
}

function getTableUsingSharedMem() {
    console.log('Inside getDataFromSharedMemory()')
    $.ajax({
        dataType: 'json',
        type: 'post',
        // url: "editrow.php?rwid=" + rwid,  /* data is received from the page itself see $_POST condition in php */
        data: {
            ajaxTrafficMonitor: 'updateData',
        }, //
        success: function (result) {
            console.log(result)
            updateTable(result['ModbusData'], 'modbusMappingTable')
            updateTable(result['IEC104Data'], 'iec104MapppingTable')
        },
    })
}

function updateTable(tableData, tableId) {
    console.log('Updating ' + tableId)
    const table = $('#' + tableId).DataTable()

    resultArrayIndex = 0
    table.rows().every(function () {
        let data = this.data()

        data[2] = tableData[resultArrayIndex++]

        this.data(data)
    })
}

function updateConnectionProgramState() {
    const deviceName = $('#deviceSearchSelect').val()

    $.ajax({
        dataType: 'json' /* enable this to get json */,
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxTrafficMonitor: 'getConnectionAndProgramState',
        },
        success: function (data) {
            console.log(data)
            const { ModbusState, IEC104ClientConnection, ProgramState } = data
            let ip = ''
            ip = $('#ip1State').closest('th').text().trim()

            /* Updating modbus data color to green if 1 / red if 0 */
            if (
                (!deviceName.includes('DI') || !deviceName.includes('AI')) &&
                Object.values(ModbusState) &&
                $('#modbusMappingTable').DataTable().data().count()
            ) {
                // console.log(ModbusState[deviceName])
                // console.log($(`#modbusMappingTable`).DataTable().column(1))
                const previousPageNo = $(`#modbusMappingTable`)
                    .DataTable()
                    .page.info().page

                $(`#modbusMappingTable`)
                    .DataTable()
                    .column(1)
                    .nodes()
                    .toJQuery()
                    .css('color', +ModbusState[deviceName] ? 'green' : 'black')

                $('#modbusMappingTable')
                    .DataTable()
                    .page(previousPageNo)
                    .draw(false)
            }

            /* IP connection state update */
            $('#ip1State').html(
                +IEC104ClientConnection['Client1']
                    ? greenBadge('Connected')
                    : redBadge('Disconnected')
            )
            ip = $('#ip2State').closest('th').text().trim()
            $('#ip2State').html(
                +IEC104ClientConnection['Client2']
                    ? greenBadge('Connected')
                    : redBadge('Disconnected')
            )
            ip = $('#ip3State').closest('th').text().trim()
            $('#ip3State').html(
                +IEC104ClientConnection['Client3']
                    ? greenBadge('Connected')
                    : redBadge('Disconnected')
            )
            ip = $('#ip4State').closest('th').text().trim()
            $('#ip4State').html(
                +IEC104ClientConnection['Client4']
                    ? greenBadge('Connected')
                    : redBadge('Disconnected')
            )
            ip = $('#ip5State').closest('th').text().trim()
            $('#ip5State').html(
                +IEC104ClientConnection['Client5']
                    ? greenBadge('Connected')
                    : redBadge('Disconnected')
            )
            ip = $('#ip6State').closest('th').text().trim()
            $('#ip6State').html(
                +IEC104ClientConnection['Client6']
                    ? greenBadge('Connected')
                    : redBadge('Disconnected')
            )
            ip = $('#ip7State').closest('th').text().trim()
            $('#ip7State').html(
                +IEC104ClientConnection['Client7']
                    ? greenBadge('Connected')
                    : redBadge('Disconnected')
            )
            ip = $('#ip8State').closest('th').text().trim()
            $('#ip8State').html(
                +IEC104ClientConnection['Client8']
                    ? greenBadge('Connected')
                    : redBadge('Disconnected')
            )

            /* Program State update */
            $('#modbusTCPProgState').html(
                +ProgramState['ModbusTCP']
                    ? greenBadge('Running')
                    : redBadge('Stopped')
            )
            $('#modbusSerialProgState').html(
                +ProgramState['ModbusSerial']
                    ? greenBadge('Running')
                    : redBadge('Stopped')
            )
            $('#digitalProgState').html(
                +ProgramState['Digital']
                    ? greenBadge('Running')
                    : redBadge('Stopped')
            )
            $('#iec104SlaveState').html(
                +ProgramState['IEC104Slave']
                    ? greenBadge('Running')
                    : redBadge('Stopped')
            )
        },
    })
}

function initializeModbusTable(tableData) {
    console.log('Initialize table data')
    console.log(tableData)
    $('#modbusMappingTable').DataTable({
        destroy: true,
        data: Object.values(tableData),
        columns: [
            {
                data: 'address',
                name: 'address',
                title: 'Modbus Address',
                visible: true,
            },
            {
                data: 'value',
                name: 'value',
                title: 'Value',
                // render: function (data, type, full, meta) {
                //     return 0
                // },
            },
        ],
        responsive: true,
        autoWidth: true,
        // pageLength: 500,
        // paging: true,
        // info: true,
        // lengthChange: true,
        // order: [[0, 'asc']],
        // dom: 'Bfrtip',
        // buttons: modifyDatatableButton(
        //     ['pdf', 'csv', 'excel'],
        //     'invisible',
        //     time,
        //     tableId,
        //     exportTitle
        // ),
    })
}

function initializeDITable(tableData) {
    console.log('Initialize table data')
    console.log(tableData)
    $('#diTable').DataTable({
        destroy: true,
        data: Object.values(tableData),
        columns: [
            {
                data: 'input_name',
                name: 'input_name',
                title: 'Input Name',
                visible: true,
            },
            {
                data: 'value',
                name: 'value',
                title: 'Value',
                // render: function (data, type, full, meta) {
                //     return 0
                // },
            },
        ],
        responsive: true,
        autoWidth: true,
        // pageLength: 500,
        // paging: true,
        // info: true,
        // lengthChange: true,
        // order: [[0, 'asc']],
        // dom: 'Bfrtip',
        // buttons: modifyDatatableButton(
        //     ['pdf', 'csv', 'excel'],
        //     'invisible',
        //     time,
        //     tableId,
        //     exportTitle
        // ),
    })
}

function initializeIEC104Table(tableData) {
    console.log('Initialize table data')
    console.log(tableData)
    $('#iec104MapppingTable').DataTable({
        destroy: true,
        data: Object.values(tableData),
        columns: [
            {
                data: 'address',
                name: 'address',
                title: 'Address',
                visible: true,
            },
            {
                data: 'object_address',
                name: 'object_address',
                title: 'Object Address',
                visible: true,
            },
            {
                data: 'value',
                name: 'value',
                title: 'Value',
                // render: function (data, type, full, meta) {
                //     return 0
                // },
            },
        ],
        responsive: true,
        autoWidth: true,
        // pageLength: 500,
        // paging: true,
        // info: true,
        // lengthChange: true,
        // order: [[0, 'asc']],
        // dom: 'Bfrtip',
        // buttons: modifyDatatableButton(
        //     ['pdf', 'csv', 'excel'],
        //     'invisible',
        //     time,
        //     tableId,
        //     exportTitle
        // ),
    })
}

function updateTableData(deviceName) {
    // const deviceName = $('#deviceSearchSelect').val()
    $.ajax({
        dataType: 'json' /* enable this to get json */,
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxTrafficMonitor: 'getDeviceData',
            searchDevice: deviceName,
        },
        success: function (data) {
            console.log(data)
            if (deviceName.includes('DI')) {
                if (data['DIValues'].length != 0) {
                    updateDITableData(data['DIValues'])
                }

                if (data['IEC104Values'].length != 0) {
                    updateIEC104TableData(data['IEC104Values'])
                }
            } else {
                if (data['ModbusValues'].length != 0) {
                    updateModbusTableData(data['ModbusValues'])
                }

                if (data['IEC104Values'].length != 0) {
                    updateIEC104TableData(data['IEC104Values'])
                }
            }
        },
    })
    /* Updating modbus table data */
}
function updateModbusTableData(modbusValues) {
    let table = $(`#modbusMappingTable`).DataTable()

    const currentTablePageViewNo = table.page.info().page

    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
        let d = this.data()

        // console.log(table.row(rowIdx).data())
        // console.log(d)

        d.value = modbusValues[+d.address]

        //	this.data(d)
        this.invalidate()
    })

    table.page(1).draw(false)
    // $('#modbusMappingTable').DataTable().draw()
}
function updateDITableData(diValues) {
    let table = $(`#diTable`).DataTable()

    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
        let d = this.data()

        // console.log(d.input_name.trim())
        // console.log(diValues[`${d.input_name.trim()}`])
        d.value = diValues[`${d.input_name.trim()}`]

        this.invalidate()
    })

    $('#diTable').DataTable().draw()
}
function updateIEC104TableData(iec104Values) {
    let table = $(`#iec104MapppingTable`).DataTable()

    const currentTablePageViewNo = table.page.info().page

    table.rows().every(function (rowIdx, tableLoop, rowLoop) {
        let d = this.data()

        // console.log(d)

        d.value = iec104Values[+d.object_address]

        this.invalidate()
    })

    table.page(1).draw(false)
}

$(function () {
    // setDatatableProperty("modbusMappingTable", []);
    // setDatatableProperty("iec104MapppingTable", []);

    //uncomment after modbus and iec104 table section finish
    setInterval(() => {
        updateConnectionProgramState()
    }, 3000)
    initializeDITable([])
    initializeModbusTable([])
    initializeIEC104Table([])

    /* Hiding DI Table on page load */
    $('#diTableDiv').hide()

    $('#deviceSearchForm').on('submit', function (event) {
        event.preventDefault()
        const deviceName = $('#deviceSearchSelect').val()

        if (INTERVAL_ID) {
            clearInterval(INTERVAL_ID)
        }
        if (deviceName.includes('DI')) {
            $('#diTableDiv').show()
            $('#modbusMasterTableDiv').hide()
        } else {
            $('#diTableDiv').hide()
            $('#modbusMasterTableDiv').show()
        }
        console.log(deviceName)
        $.ajax({
            dataType: 'json' /* enable this to get json */,
            type: 'post',
            data: {
                //to differentiate ajax call for php
                ajaxTrafficMonitor: 'getDeviceAddressDetails',
                searchDevice: deviceName,
            },
            success: function (data) {
                console.log(data)
                if (deviceName.includes('DI')) {
                    if (data['DI_Table']) {
                        // if (data['DI_Table'].length != 0) {
                        /* Initializing DI Table */
                        initializeDITable(data['DI_Table'])

                        setTimeout(() => {
                            INTERVAL_ID = setInterval(() => {
                                updateTableData(deviceName)
                            }, 3000)
                        }, 2000)
                    }
                } else {
                    /* Initializing modbus table */
                    if (data['Modbus_Table']) {
                        // if (data['Modbus_Table'].length != 0) {
                        initializeModbusTable(data['Modbus_Table'])
                        setTimeout(() => {
                            INTERVAL_ID = setInterval(() => {
                                updateTableData(deviceName)
                            }, 3000)
                        }, 2000)
                    }
                }
                if (data['IEC104_Table']) {
                    // if (data['IEC104_Table'].length != 0) {
                    initializeIEC104Table(data['IEC104_Table'])
                }
            },
        })
    })

    $.ajax({
        dataType: 'json' /* enable this to get json */,
        type: 'post',
        data: {
            //to differentiate ajax call for php
            ajaxTrafficMonitor: 'getAllDetails',
        },
        success: function (data) {
            if (data === 'fail') {
                alert('Could not delete modbus device.')
            } else {
                // console.log(data)
                //reloads table
                // initializeTable('modbusMappingTable', data['Modbus_Table'])
                // initializeTable('iec104MapppingTable', data['IEC104_Table'])

                // setInterval(() => {
                //     updateTableUsingTxt('modbusMappingTable', 0)
                // }, 5000)
                // setInterval(() => {
                //     updateTableUsingTxt(
                //         'iec104MapppingTable',
                //         0,
                //         data['IEC104_Table']
                //     )
                // }, 5000)
                setInterval(() => {
                    // getTableUsingSharedMem()
                }, 3000)
            }
        },
    })
})
