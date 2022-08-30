let MAX_ALLOWED_IEC104_POINTS = 16
var ROWS_PER_COLUMN = 10
const MAX_MAPPING_COLUMNS = 5

function showStructuredBlock(formId) {
    $(`#${formId} #structuredBlockAddr`).show()
    $(`#${formId} #structuredBlockPonts`).show()
    $(`#${formId} #unstructuredBlock`).hide()
}
function showUnstructuredBlock(formId) {
    $(`#${formId} #structuredBlockAddr`).hide()
    $(`#${formId} #structuredBlockPonts`).hide()
    $(`#${formId} #unstructuredBlock`).show()
}

$(function () {
    /* Show/Hide Structured/Unstructed address & points input field */
    // $('#objslaveaddtype,#eslaveadd').on('change', function () {
    //     const val = $(this).val()
    //     const formId = $(this).closest('form').attr('id')
    //     const modalId = $(this).closest('div.modal.fade').attr('id')
    //     console.log(`obj addr type selected : ${val}`)
    //     console.log()
    //     console.log($(`#${modalId} #structuredBlock`))
    //     console.log($(`#${modalId} #unstructuredBlock`))
    //     if (val == 1) {
    //         console.log('Showing Structed & Hiding Unstructed 1')
    //         showStructuredBlock(formId)
    //     } else {
    //         console.log('Showing Unstructed & Hiding Structed 0')
    //         showUnstructuredBlock(formId)
    //     }
    // })

    $('form #addModbusIEC104AddrBtn').on('click', function (e) {
        e.preventDefault()
        console.log('addipport  element clicked')
        const formId = $(this).closest('form').prop('id')
        console.log(formId)
        appendMappingAddressElement(formId)
    })

    $('form #modbusIEC104AddrMapDiv').on('click', '.deleteBtn', function (e) {
        e.preventDefault()
        console.log('deleteing')
        const deletedRowId = $(this)
            .closest('div[data-row-id]')
            .data('row-id') /* Getting Row id to delete*/
        const formId = $(this).closest('form').prop('id')
        const slaveType = getSelected104SlaveType(formId)
        const prevColId = $(this).closest('div[data-col-id]').data('col-id')

        console.log(
            $(`#${formId} #modbusIEC104AddrMapDiv #addrMapRow_${deletedRowId}`)
        )
        /* Deleting Row */
        $(
            `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${prevColId} #addrMapRow_${deletedRowId}`
        ).remove()

        /* Getting total row length */
        const totalMappingRows = $(
            `#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`
        ).length

        console.log(totalMappingRows)

        if (totalMappingRows < 1) {
            appendMappingAddressElement(formId)
        } else if (deletedRowId < MAX_ALLOWED_IEC104_POINTS) {
            // $(`#${formId} #addModbusIEC104AddrBtn`).show()
            // $(`#${formId} div[id^=addrMapRow_2] input[id="modbus_p0_2"]`).attr({
            //     id: 'modbus_p0_1',
            //     name: 'modbus_p0_1',
            // })
            // $(`#${formId} div[id^=addrMapRow_2] input[id="iec1042"]`).attr({
            //     id: 'iec1041',
            //     name: 'iec1041',
            // })
            // $(`#${formId} div[id^=addrMapRow_2]`).attr({
            //     id: 'addrMapRow_1',
            //     'data-row-id': '1',
            // })

            console.log('-----------------')
            console.log($(`#${formId} #modbusIEC104AddrMapDiv`).children())
            console.log(
                $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`)
            )

            $(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).each(
                (index, ele) => {
                    const currentRowId = $(ele).data('row-id')
                    const currentColId = $(ele)
                        .closest('div[data-col-id]')
                        .data('col-id')
                    // const currentColId = Math.ceil(currentRowId/ROWS_PER_COLUMN)
                    const newRowId = index + 1
                    const newColId = Math.ceil(newRowId / ROWS_PER_COLUMN)
                    if (currentRowId < deletedRowId) {
                        return
                    }
                    // console.log(ele)
                    // console.log($(ele).find('span'))

                    /* Updating modbus point 1 row index*/
                    $(ele).find('span').text(newRowId)
                    console.log($(ele).find('span'))

                    $(ele)
                        .find(':input:eq(0)')
                        .attr({
                            id: 'modbus_p0_' + newRowId,
                            name: 'modbus_p0_' + newRowId,
                        })

                    /* For Double Point */
                    if (slaveType >= 4 && slaveType <= 6) {
                        $(ele)
                            .find(':input:eq(1)')
                            .attr({
                                id: 'modbus_p1_' + newRowId,
                                name: 'modbus_p1_' + newRowId,
                            })

                        $(ele)
                            .find(':input:eq(2)')
                            .attr({
                                id: 'iec104_' + newRowId,
                                name: 'iec104_' + newRowId,
                            })
                    } else {
                        $(ele)
                            .find(':input:eq(1)')
                            .attr({
                                id: 'iec104_' + newRowId,
                                name: 'iec104_' + newRowId,
                            })
                    }
                    $(ele).attr({
                        id: 'addrMapRow_' + newRowId,
                        'data-row-id': newRowId,
                    })

                    if (currentColId === newColId) {
                        return
                    }

                    /* Adding updated row to new column id */
                    $(
                        `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${newColId}`
                    ).append(ele)

                    /* Deleting updated row from previous column */
                    $(
                        `#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${currentColId} #addrMapRow_${currentRowId}`
                    ).remove()

                    // $(ele).find(':input:eq(0)')
                    // $(ele).find('nth').attr({
                    //         id: 'modbus_p0_'+index,
                    //         name: 'modbus_p0_1'+index,
                    //     })
                }
            ) //end of each

            // /* Deleting column */
            // if(totalMappingRows )
            console.log('-----------------')
        }
    })
})

/**
 * Returns id number  of ip and port element added
 * @param {*} formId
 * @returns
 */
function appendMappingAddressElement(formId) {
    const slaveType = getSelected104SlaveType(formId)
    const bitMaskingAvail = isBitMaskingEnabled(formId)
    let colId = 1
    let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv  div[data-row-id]`)
        .length
        ? +$(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`).length
        : 0

    let htmlEle = ''

    // let totalRows = $(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).data(
    //     'id'
    // )
    //     ? +$(`#${formId} #modbusIEC104AddrMapDiv > div:last-child`).data('id')
    //     : 0

    console.log('Total Rows before inserting : ' + totalRows)

    totalRows++

    if (slaveType >= 1 && slaveType <= 3) {
        htmlEle = getSinglePointHTMLEle(totalRows, formId)
    } else if (slaveType >= 4 && slaveType <= 6) {
        htmlEle = getDoublePointHTMLEle(totalRows, formId)
    } else {
        htmlEle = getAnalogHTMLEle(totalRows)
    }

    // console.log(htmlEle)
    // $(`#${formId} #modbusIEC104AddrMapDiv`).find('div').last().css({
    //     'flex-direction': 'column-reverse',
    // })

    colId = Math.ceil(totalRows / ROWS_PER_COLUMN)

    console.log(isMappingColumnPresent(formId, colId))
    /* Creating column for dividing rows in equal part if col is not created*/
    if (
        !isMappingColumnPresent(formId, colId) &&
        totalRows % ROWS_PER_COLUMN == 1
    ) {
        $(`#${formId} #modbusIEC104AddrMapDiv`).append(
            getColumnDivHTMLElements(colId)
        )
    }

    $(`#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${colId}`).append(htmlEle)

    console.log('Total Rows after inserting : ' + totalRows)
    console.log($(`#${formId} #modbusIEC104AddrMapDiv div[data-row-id]`))

    if (totalRows >= MAX_ALLOWED_IEC104_POINTS) {
        console.log('MAX LIMIT REACHED! Hiding ADD Button.')
        $(`#${formId} #addModbusIEC104AddrBtn`).hide()
    }

    return totalRows
}

function clearAllMappings(formId) {
    $(`#${formId} #modbusIEC104AddrMapDiv`).empty()
}

function setAllowedIEC104Points(formId) {
    const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
    const slaveType = getSelected104SlaveType(formId)
    const selectedDevice = getSelected104SlaveDevice(formId)
    const iec104Points = getIEC104MaxPointsForSelectedType(formId)

    console.log('Setting Allowed Max Points for device ' + selectedDevice)
    if (selectedDevice.includes('AI-') || selectedDevice.includes('DI-')) {
        MAX_ALLOWED_IEC104_POINTS = 1
    } else {
        const remainingModbusPoints = getModbusRemainingPointsCount(
            formId,
            selectedDevice
        )

        console.log('Remaining Points : ' + remainingModbusPoints)
        console.log('IEC104 Max points allowed : ' + iec104Points)
        /* For Double Point ASDU Type it requires 2 modbus bit so 1/2 of actual points */
        if (slaveType >= 4 && slaveType <= 6) {
            remainingModbusPoints = remainingModbusPoints / 2
        }
        MAX_ALLOWED_IEC104_POINTS =
            remainingModbusPoints < iec104Points
                ? remainingModbusPoints
                : iec104Points
    }

    /* Dividing rows insertion into equal parts to be shown within each column */
    ROWS_PER_COLUMN = Math.floor(
        MAX_ALLOWED_IEC104_POINTS / MAX_MAPPING_COLUMNS
    )

    console.log('MAX_ALLOWED_IEC104_POINTS = ' + MAX_ALLOWED_IEC104_POINTS)
    $(`#${pointsId}`).prop('max', MAX_ALLOWED_IEC104_POINTS)
    $(`#${pointsId}`).val(MAX_ALLOWED_IEC104_POINTS)
}
function getModbusRemainingPointsCount(formId, rowid) {
    const pointsId = formId.includes('add') ? 'objpoint' : 'enopoints'
    const slaveType = getSelected104SlaveType(formId)
    const modbusPoints = $(`#${pointsId}`).data('modbus-points')

    let mappedPoints = 0

    const bitMaskingAvail = isBitMaskingEnabled(formId)

    $(`#example3`)
        .DataTable()
        .rows()
        .every(function (rowIdx, tableLoop, rowLoop) {
            const d = this.data()

            /* Matching rowid with all iec104 mapped rows */
            if (+rowid === +d[1]) {
                /* Adding modbus points for mapped row */
                mappedPoints = mappedPoints + +d[6]
            }
        })

    /**
     * Since Bitmasking set to true maximum allowed points is 16 which is 2-byte length for 1 single address
     *
     */
    if (bitMaskingAvail) {
        return 16
    }

    // console.log('ModbusPoints : ' + modbusPoints)
    // console.log('Mapped Points :' + mappedPoints)
    // console.log('Remaining Points :' + (modbusPoints - mappedPoints))
    return modbusPoints - mappedPoints
}

function getIEC104MaxPointsForSelectedType(formId) {
    const slaveType = +getSelected104SlaveType(formId)
    const addressType = +getSelectedAddressType(formId)
    console.log('@Slave Type : ' + slaveType)
    let iec104Points = 0

    /* Single Point without time tag */
    if (slaveType === 1) {
        /* Structured */
        if (addressType === 1) {
            iec104Points = 127
        } else {
            /* Unstructured */
            iec104Points = 81
        }
    } else if (slaveType === 2) {
        /* single point with cp56time time tag */
        if (addressType === 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType === 3) {
        /*single point with cp24time time tag */
        if (addressType === 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType === 4) {
        /*double point with out time tag */
        if (addressType === 1) {
            iec104Points = 127
        } else {
            iec104Points = 81
        }
    } else if (slaveType === 5) {
        /*double point with cp56time time tag */
        if (addressType === 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType === 6) {
        /*double point with cp24time time tag*/
        if (addressType === 1) {
            iec104Points = 30
        } else {
            iec104Points = 22
        }
    } else if (slaveType === 7) {
        /*Mesasurd scaled point with out time tag*/
        if (addressType === 1) {
            iec104Points = 80
        } else {
            iec104Points = 40
        }
    } else if (slaveType === 8) {
        /*Mesasurd scaled point with cp56time time tag*/
        if (addressType === 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType === 9) {
        /*Mesasurd scaled point with cp24time time tag */
        if (addressType === 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType === 10) {
        /*Mesasurd short (float) point with out time tag*/
        if (addressType === 1) {
            iec104Points = 48
        } else {
            iec104Points = 30
        }
    } else if (slaveType === 11) {
        /*Mesasurd short (float) point with cp56time time tag*/
        if (addressType === 1) {
            iec104Points = 20
        } else {
            iec104Points = 16
        }
    } else if (slaveType === 12) {
        /*Mesasurd short (float) point with cp24time time tag*/
        if (addressType === 1) {
            iec104Points = 20
        } else {
            iec104Points = 16
        }
    } else if (slaveType === 13) {
        /*Mesasurd normalized point with out time tag*/
        if (addressType === 1) {
            iec104Points = 80
        } else {
            iec104Points = 40
        }
    } else if (slaveType === 14) {
        /*Mesasurd normalized point with cp56time time tag*/
        if (addressType === 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    } else if (slaveType === 15) {
        /*Mesasurd normalized point with cp24time time tag*/
        if (addressType === 1) {
            iec104Points = 24
        } else {
            iec104Points = 18
        }
    }
    return iec104Points
}

function getAnalogHTMLEle(id) {
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="65535" class="slider form-control" placeholder="Enter Modbus Address" required>
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required>
    </div>
    <div>
        <button id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}
function getSinglePointHTMLEle(id, formId) {
    const bitMaskingAvail = isBitMaskingEnabled(formId)

    const max = bitMaskingAvail
        ? 15
        : 65535 /* If Bit Masking is enabled then maximum available bit length is 16 (0-15) since Modbus Address has 2-byte values*/
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="${max}" class="slider form-control" placeholder="Enter Modbus Address" required>
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required>
    </div>
    <div>
        <button id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}
function getDoublePointHTMLEle(id, formId) {
    const bitMaskingAvail = isBitMaskingEnabled(formId)

    const max = bitMaskingAvail
        ? 15
        : 65535 /* If Bit Masking is enabled then maximum available bit length is 16 (0-15) since Modbus Address has 2-byte values*/
    const htmlEle = `<div id="addrMapRow_${id}" class="form-group" style="display:flex;align-items: center;" data-row-id="${id}">
    <div style="padding-right: 10px;">
        <span>${id}</span>
    </div>
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p0_${id}" name="modbus_p0_${id}" min="0" max="${max}" class="slider form-control" placeholder="Enter Modbus Address" required>
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="modbus_p1_${id}" name="modbus_p1_${id}" min="0" max="${max}" class="slider form-control" placeholder="Enter Modbus Address" required>
    </div> 
    <div style="padding-right: 10px;">
        <input type="number" id="iec104_${id}" name="iec104_${id}" min="0" max="65535" class="slider form-control" placeholder="Enter IEC104 Address" required>
    </div>
    <div>
        <button id="${id}" class="btn btn-danger deleteBtn"><i class="glyphicon glyphicon-trash"></i></button>
    </div>
    </div>`
    return htmlEle
}
function getColumnDivHTMLElements(id) {
    const htmlEle = `<div id="addrMapCol_${id}" data-col-id="${id}" style="display: inline-flex;flex-direction: column;padding: 0px 10px;border-right-style: solid;border-right-width: 2px;"> </div>`
    return htmlEle
}
function isMappingColumnPresent(formId, colId) {
    return $(`#${formId} #modbusIEC104AddrMapDiv #addrMapCol_${colId}`).length
        ? true
        : false
}
