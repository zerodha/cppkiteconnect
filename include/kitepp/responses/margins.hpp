/*
 *  Licensed under the MIT License <http://opensource.org/licenses/MIT>.
 *  SPDX-License-Identifier: MIT
 *
 *  Copyright (c) 2020-2023 Bhumit Attarde
 *
 *  Permission is hereby  granted, free of charge, to any  person obtaining a
 * copy of this software and associated  documentation files (the "Software"),
 * to deal in the Software  without restriction, including without  limitation
 * the rights to  use, copy,  modify, merge,  publish, distribute,  sublicense,
 * and/or  sell copies  of  the Software,  and  to  permit persons  to  whom the
 * Software  is furnished to do so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 *  THE SOFTWARE  IS PROVIDED "AS  IS", WITHOUT WARRANTY  OF ANY KIND,  EXPRESS
 * OR IMPLIED,  INCLUDING BUT  NOT  LIMITED TO  THE  WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR  A PARTICULAR PURPOSE AND  NONINFRINGEMENT. IN
 * NO EVENT  SHALL THE AUTHORS  OR COPYRIGHT  HOLDERS  BE  LIABLE FOR  ANY
 * CLAIM,  DAMAGES OR  OTHER LIABILITY, WHETHER IN AN ACTION OF  CONTRACT, TORT
 * OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE  OR THE
 * USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

#pragma once

#include <cstdint>
#include <string>

#include "../utils.hpp"
#include "rapidcsv/src/rapidcsv.h"
#include "rapidjson/include/rapidjson/document.h"
#include "rapidjson/include/rapidjson/rapidjson.h"

namespace kiteconnect {

using std::string;
namespace rj = rapidjson;
namespace kc = kiteconnect;
namespace utils = kc::internal::utils;

struct orderCharges {
    orderCharges() = default;
    explicit orderCharges(const rj::Value::Object& val) { parse(val); };

    void parse(const rj::Value::Object& val) {
        transactionTax = utils::json::get<double>(val, "transaction_tax");
        exchangeTurnoverCharge =
            utils::json::get<double>(val, "exchange_turnover_charge");
        sebiTurnoverCharge =
            utils::json::get<double>(val, "sebi_turnover_charge");
        brokerage = utils::json::get<double>(val, "brokerage");
        stampDuty = utils::json::get<double>(val, "stamp_duty");
        total = utils::json::get<double>(val, "total");
        transactionTaxType =
            utils::json::get<string>(val, "transaction_tax_type");
        gst = utils::json::get<utils::json::JsonObject, Gst>(val, "gst");
    };

    double transactionTax = -1;
    double exchangeTurnoverCharge = -1;
    double sebiTurnoverCharge = -1;
    double brokerage = -1;
    double stampDuty = -1;
    double total = -1;
    string transactionTaxType;
    struct Gst {
        Gst() = default;
        explicit Gst(const rj::Value::Object& val) { parse(val); };

        void parse(const rj::Value::Object& val) {
            igst = utils::json::get<double>(val, "igst");
            cgst = utils::json::get<double>(val, "cgst");
            sgst = utils::json::get<double>(val, "sgst");
            total = utils::json::get<double>(val, "total");
        };

        double igst = -1;
        double cgst = -1;
        double sgst = -1;
        double total = -1;
    } gst;
};

/// Parameters required by the margin methods.
struct marginsParams {
    marginsParams() = default;

    GENERATE_FLUENT_METHOD(marginsParams, double, quantity, Quantity);
    GENERATE_FLUENT_METHOD(marginsParams, double, price, Price);
    GENERATE_FLUENT_METHOD(marginsParams, double, triggerPrice, TriggerPrice);
    GENERATE_FLUENT_METHOD(marginsParams, const string&, exchange, Exchange);
    GENERATE_FLUENT_METHOD(
        marginsParams, const string&, tradingsymbol, Tradingsymbol);
    GENERATE_FLUENT_METHOD(
        marginsParams, const string&, transactionType, TransactionType);
    GENERATE_FLUENT_METHOD(marginsParams, const string&, variety, Variety);
    GENERATE_FLUENT_METHOD(marginsParams, const string&, product, Product);
    GENERATE_FLUENT_METHOD(marginsParams, const string&, orderType, OrderType);

    double quantity = 0;
    double price = 0;
    double triggerPrice = 0;
    string exchange;
    string tradingsymbol;
    string transactionType;
    string variety;
    string product;
    string orderType;
};

/// Parameters required by `getOrderCharges`.
struct orderChargesParams {
    orderChargesParams() = default;

    GENERATE_FLUENT_METHOD(orderChargesParams, double, quantity, Quantity);
    GENERATE_FLUENT_METHOD(
        orderChargesParams, double, averagePrice, AveragePrice);
    GENERATE_FLUENT_METHOD(orderChargesParams, const string&, orderId, OrderId);
    GENERATE_FLUENT_METHOD(
        orderChargesParams, const string&, exchange, Exchange);
    GENERATE_FLUENT_METHOD(
        orderChargesParams, const string&, tradingsymbol, Tradingsymbol);
    GENERATE_FLUENT_METHOD(
        orderChargesParams, const string&, transactionType, TransactionType);
    GENERATE_FLUENT_METHOD(orderChargesParams, const string&, variety, Variety);
    GENERATE_FLUENT_METHOD(orderChargesParams, const string&, product, Product);
    GENERATE_FLUENT_METHOD(
        orderChargesParams, const string&, orderType, OrderType);

    double quantity = 0;
    double averagePrice = 0;
    string orderId;
    string exchange;
    string tradingsymbol;
    string transactionType;
    string variety;
    string product;
    string orderType;
};

/// Represents margins required for placing an order.
struct orderMargins {
    orderMargins() = default;
    explicit orderMargins(const rj::Value::Object& val) { parse(val); };

    void parse(const rj::Value::Object& val) {
        type = utils::json::get<string>(val, "type");
        tradingSymbol = utils::json::get<string>(val, "tradingsymbol");
        exchange = utils::json::get<string>(val, "exchange");
        span = utils::json::get<double>(val, "span");
        exposure = utils::json::get<double>(val, "exposure");
        optionPremium = utils::json::get<double>(val, "option_premium");
        additional = utils::json::get<double>(val, "additional");
        bo = utils::json::get<double>(val, "bo");
        cash = utils::json::get<double>(val, "cash");
        var = utils::json::get<double>(val, "var");
        pnl = utils::json::get<utils::json::JsonObject, PNL>(val, "pnl");
        total = utils::json::get<double>(val, "total");
        leverage = utils::json::get<double>(val, "leverage");
        charges = utils::json::get<utils::json::JsonObject, orderCharges>(
            val, "charges");
    };

    double span = -1;
    double exposure = -1;
    double optionPremium = -1;
    double additional = -1;
    double bo = -1;
    double cash = -1;
    double var = -1;
    double total = -1;
    double leverage = -1;
    string type;
    string tradingSymbol;
    string exchange;
    struct PNL {
        PNL() = default;
        explicit PNL(const rj::Value::Object& val) { parse(val); };

        void parse(const rj::Value::Object& val) {
            realised = utils::json::get<double>(val, "realised");
            unrealised = utils::json::get<double>(val, "unrealised");
        };

        double realised = -1;
        double unrealised = -1;
    } pnl;
    orderCharges charges;
};

struct basketMargins {
    basketMargins() = default;
    explicit basketMargins(const rj::Value::Object& val) { parse(val); };

    void parse(const rj::Value::Object& val) {
        initial = utils::json::get<utils::json::JsonObject, orderMargins>(
            val, "initial");
        final = utils::json::get<utils::json::JsonObject, orderMargins>(
            val, "final");
        charges = utils::json::get<utils::json::JsonObject, orderCharges>(
            val, "charges");

        rj::Value ordersVal(rj::kArrayType);
        utils::json::get<utils::json::JsonArray>(val, ordersVal, "orders");
        for (auto& i : ordersVal.GetArray()) {
            orders.emplace_back(i.GetObject());
        };
    };

    orderMargins initial;
    orderMargins final;
    std::vector<orderMargins> orders;
    orderCharges charges;
};

/// Represents charges for an executed order (virtual contract note).
struct virtualContractNote {
    virtualContractNote() = default;
    explicit virtualContractNote(const rj::Value::Object& val) { parse(val); };

    void parse(const rj::Value::Object& val) {
        transactionType = utils::json::get<string>(val, "transaction_type");
        tradingSymbol = utils::json::get<string>(val, "tradingsymbol");
        exchange = utils::json::get<string>(val, "exchange");
        variety = utils::json::get<string>(val, "variety");
        product = utils::json::get<string>(val, "product");
        orderType = utils::json::get<string>(val, "order_type");
        quantity = utils::json::get<double>(val, "quantity");
        price = utils::json::get<double>(val, "price");
        charges = utils::json::get<utils::json::JsonObject, orderCharges>(
            val, "charges");
    };

    double quantity = -1;
    double price = -1;
    string transactionType;
    string tradingSymbol;
    string exchange;
    string variety;
    string product;
    string orderType;
    orderCharges charges;
};
} // namespace kiteconnect