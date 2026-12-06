//
// Created by sukai on 2022/12/21.
//
#include "tigerapi/quote_client.h"
#include "tigerapi/contract_util.h"
#include "tigerapi/utils.h"


namespace TIGER_API {
    namespace {
        vector<Kline> parse_klines(const value &result) {
            vector<Kline> klines;
            for (const auto &bar: result.as_array()) {
                vector<KlineItem> kline_items;
                for (const auto &item: bar.at(U("items")).as_array()) {
                    KlineItem kline_item;
                    kline_item.from_json(item);
                    kline_items.push_back(kline_item);
                }
                Kline kline;
                kline.symbol = bar.at(U("symbol")).as_string();
                kline.items = kline_items;
                kline.period = bar.at(U("period")).as_string();
                klines.push_back(kline);
            }
            return klines;
        }
    }

    QuoteClient::QuoteClient(const ClientConfig &cf, bool is_grab_permission) : TigerClient(cf) {
        if (is_grab_permission) {
            grab_quote_permission();
        }
    }

    value QuoteClient::grab_quote_permission() {
        value obj = value::object(true);
        return post(GRAB_QUOTE_PERMISSION, obj);
    }

    value QuoteClient::get_symbols(Market market, bool include_otc) {
        value obj = value::object(true);
        obj[P_MARKET] = value::string(enum_to_str(market));
        obj[P_INCLUDE_OTC] = value::boolean(include_otc);
        return post(ALL_SYMBOLS, obj);
    }

    value QuoteClient::get_quote_stock_trade(const value &symbols) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        return post(QUOTE_STOCK_TRADE, obj);
    }

    value QuoteClient::get_all_symbol_names(Market market, bool include_otc) {
        return get_all_symbol_names(enum_to_str(market), include_otc);
    }

    value QuoteClient::get_all_symbol_names(utility::string_t market, bool include_otc) {
        value obj = value::object(true);
        obj[P_MARKET] = value::string(market);
        obj[P_INCLUDE_OTC] = value::boolean(include_otc);
        return post(ALL_SYMBOL_NAMES, obj);
    }

    value QuoteClient::get_market_state(utility::string_t market) {
        value obj = value::object(true);
        obj[P_MARKET] = value::string(market);
        return post(MARKET_STATE, obj);
    }

    value
    QuoteClient::get_brief(const value &symbols, bool include_hour_trading, bool include_ask_bid, QuoteRight right) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[U("include_hour_trading")] = include_hour_trading;
        obj[U("include_ask_bid")] = include_ask_bid;
        obj[P_RIGHT] = value::string(enum_to_str(right));
        return post(BRIEF, obj);
    }

    value QuoteClient::get_stock_detail(const value &symbols, utility::string_t lang, utility::string_t sec_type) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        if (!sec_type.empty()) {
            obj[P_SEC_TYPE] = value::string(sec_type);
        }
        return post(STOCK_DETAIL, obj);
    }

    value QuoteClient::get_timeline(const value &symbols, bool include_hour_trading, time_t begin_time) {
        return get_timeline(symbols, include_hour_trading, begin_time, SecType::ALL);
    }

    value QuoteClient::get_timeline(const value &symbols, bool include_hour_trading, time_t begin_time,
                                    SecType sec_type) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[U("include_hour_trading")] = include_hour_trading;
        obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
        if (sec_type != SecType::ALL) {
            obj[P_SEC_TYPE] = value::string(enum_to_str(sec_type));
        }
        return post(TIMELINE, obj);
    }

    value QuoteClient::get_kline(const value &symbols, utility::string_t period, time_t begin_time,
                                 time_t end_time, utility::string_t right, int limit,
                                 utility::string_t page_token) {
        return get_kline(symbols, period, begin_time, end_time, right, limit, page_token, SecType::ALL);
    }

    value QuoteClient::get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time, utility::string_t right,
                                 int limit, utility::string_t page_token, SecType sec_type) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[P_PERIOD] = value::string(period);
        obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
        obj[P_END_TIME] = value::number(static_cast<int64_t>(end_time));
        obj[P_RIGHT] = value::string(right);
        obj[P_LIMIT] = limit;
        obj[P_PAGE_TOKEN] = value::string(page_token);
        if (sec_type != SecType::ALL) {
            obj[P_SEC_TYPE] = value::string(enum_to_str(sec_type));
        }
        return post(KLINE, obj);
    }

    value QuoteClient::get_kline(const value &symbols, utility::string_t period, time_t begin_time,
                                 time_t end_time, utility::string_t right, int limit,
                                 utility::string_t page_token, TradingSession trade_session) {
        return get_kline(symbols, period, begin_time, end_time, right, limit, page_token,
                         trade_session, SecType::ALL);
    }

    value QuoteClient::get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                                  utility::string_t right, int limit, utility::string_t page_token,
                                  TradingSession trade_session, SecType sec_type) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[P_PERIOD] = value::string(period);
        obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
        obj[P_END_TIME] = value::number(static_cast<int64_t>(end_time));
        obj[P_RIGHT] = value::string(right);
        obj[P_LIMIT] = limit;
        obj[P_PAGE_TOKEN] = value::string(page_token);
        obj[P_TRADE_SESSION] = value::string(enum_to_str(trade_session));
        if (sec_type != SecType::ALL) {
            obj[P_SEC_TYPE] = value::string(enum_to_str(sec_type));
        }
        return post(KLINE, obj);
    }

    value
    QuoteClient::get_kline(const value &symbols, BarPeriod period, time_t begin_time, time_t end_time, QuoteRight right,
                           int limit, utility::string_t page_token) {
        return get_kline(symbols, period, begin_time, end_time, right, limit, page_token, SecType::ALL);
    }

    value
    QuoteClient::get_kline(const value &symbols, BarPeriod period, time_t begin_time, time_t end_time, QuoteRight right,
                           int limit, utility::string_t page_token, SecType sec_type) {
        return get_kline(symbols, enum_to_str(period), begin_time, end_time, enum_to_str(right), limit,
                         page_token, sec_type);
    }

    value QuoteClient::get_kline(const value &symbols, BarPeriod period, time_t begin_time, time_t end_time,
                                  QuoteRight right, int limit, utility::string_t page_token,
                                  TradingSession trade_session) {
        return get_kline(symbols, period, begin_time, end_time, right, limit, page_token,
                         trade_session, SecType::ALL);
    }

    value QuoteClient::get_kline(const value &symbols, BarPeriod period, time_t begin_time, time_t end_time,
                                  QuoteRight right, int limit, utility::string_t page_token,
                                  TradingSession trade_session, SecType sec_type) {
        return get_kline(symbols, enum_to_str(period), begin_time, end_time, enum_to_str(right), limit,
                         page_token, trade_session, sec_type);
    }

    vector<Kline> QuoteClient::get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                           int limit, utility::string_t right, utility::string_t page_token) {
        return get_kline(symbols, period, begin_time, end_time, limit, right, page_token, SecType::ALL);
    }

    vector<Kline> QuoteClient::get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                           int limit, utility::string_t right, utility::string_t page_token, SecType sec_type) {
        return parse_klines(get_kline(symbols, period, begin_time, end_time, right, limit, page_token, sec_type));
    }

    vector<Kline> QuoteClient::get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                                         int limit, utility::string_t right, utility::string_t page_token,
                                         TradingSession trade_session) {
        return get_kline(symbols, period, begin_time, end_time, limit, right, page_token,
                         trade_session, SecType::ALL);
    }

    vector<Kline> QuoteClient::get_kline(const value &symbols, utility::string_t period, time_t begin_time, time_t end_time,
                                         int limit, utility::string_t right, utility::string_t page_token,
                                         TradingSession trade_session, SecType sec_type) {
        return parse_klines(get_kline(symbols, period, begin_time, end_time, right, limit, page_token,
                                      trade_session, sec_type));
    }

    value QuoteClient::get_history_timeline(const value &symbols, utility::string_t date, QuoteRight right) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[P_DATE] = value::string(date);
        obj[P_RIGHT] = value::string(enum_to_str(right));
        return post(HISTORY_TIMELINE, obj);
    }

    value
    QuoteClient::get_trade_tick(const value &symbols, TradingSession trade_session, long begin_index, long end_index,
                                int limit) {
        return get_trade_tick(symbols, begin_index, end_index, enum_to_str(trade_session), limit);
    }

    value QuoteClient::get_trade_tick(const value &symbols, long begin_index,
                                                    long end_index, utility::string_t trade_session, int limit) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[P_TRADE_SESSION] = value::string(trade_session);
        obj[P_BEGIN_INDEX] = value::number(static_cast<int64_t>(begin_index));
        obj[P_END_INDEX] = value::number(static_cast<int64_t>(end_index));
        obj[P_LIMIT] = limit;
        return post(TRADE_TICK, obj);
    }

    value QuoteClient::get_quote_real_time_value(const value &symbols) {
        return get_quote_real_time_value(symbols, SecType::ALL);
    }

    value QuoteClient::get_quote_real_time_value(const value &symbols, SecType sec_type) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (sec_type != SecType::ALL) {
            obj[P_SEC_TYPE] = value::string(enum_to_str(sec_type));
        }
        return post(QUOTE_REAL_TIME, obj);
    }

    value QuoteClient::get_quote_real_time_value(const value &symbols, bool include_overnight) {
        return get_quote_real_time_value(symbols, SecType::ALL, include_overnight);
    }

    value QuoteClient::get_quote_real_time_value(const value &symbols, SecType sec_type, bool include_overnight) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (sec_type != SecType::ALL) {
            obj[P_SEC_TYPE] = value::string(enum_to_str(sec_type));
        }
        obj[U("include_overnight")] = value::boolean(include_overnight);
        return post(QUOTE_REAL_TIME, obj);
    }

    vector<RealtimeQuote> QuoteClient::get_quote_real_time(const value &symbols) {
        return get_quote_real_time(symbols, SecType::ALL);
    }

    vector<RealtimeQuote> QuoteClient::get_quote_real_time(const value &symbols, SecType sec_type) {
        value result = get_quote_real_time_value(symbols, sec_type);
        json::array result_array = result.as_array();
        vector<RealtimeQuote> quotes;
        for (const auto &item: result_array) {
            RealtimeQuote realtime_quote;
            realtime_quote.from_json(item);
            quotes.push_back(realtime_quote);

        }
        return quotes;
    }

    vector<RealtimeQuote> QuoteClient::get_quote_real_time(const value &symbols, bool include_overnight) {
        return get_quote_real_time(symbols, SecType::ALL, include_overnight);
    }

    vector<RealtimeQuote> QuoteClient::get_quote_real_time(const value &symbols, SecType sec_type, bool include_overnight) {
        value result = get_quote_real_time_value(symbols, sec_type, include_overnight);
        vector<RealtimeQuote> quotes;
        for (const auto &item : result.as_array()) {
            RealtimeQuote quote;
            quote.from_json(item);
            quotes.push_back(quote);
        }
        return quotes;
    }

    value QuoteClient::get_quote_delay(const value &symbols) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        return post(QUOTE_DELAY, obj);
    }

    value QuoteClient::get_quote_depth(const value &symbols, Market market) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[P_MARKET] = value::string(enum_to_str(market));
        return post(QUOTE_DEPTH, obj);
    }

    value QuoteClient::get_quote_depth(const value &symbols, Market market, TradingSession trade_session) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[P_MARKET] = value::string(enum_to_str(market));
        obj[P_TRADE_SESSION] = value::string(enum_to_str(trade_session));
        return post(QUOTE_DEPTH, obj);
    }

    value QuoteClient::get_quote_shortable_stocks(const value &symbols) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        return post(QUOTE_SHORTABLE_STOCKS, obj);
    }

    value QuoteClient::get_quote_permission() {
        value obj = value::object(true);
        return post(GET_QUOTE_PERMISSION, obj);
    }

    value QuoteClient::get_trading_calendar(Market market, utility::string_t begin_date, utility::string_t end_date) {
        return get_trading_calendar(enum_to_str(market), begin_date, end_date);
    }

    value QuoteClient::get_trading_calendar(utility::string_t market, utility::string_t begin_date, utility::string_t end_date) {
        value obj = value::object(true);
        obj[P_MARKET] = value::string(market);
        obj[P_BEGIN_DATE] = value::string(begin_date);
        obj[P_END_DATE] = value::string(end_date);
        return post(TRADING_CALENDAR, obj);
    }

    value QuoteClient::get_stock_broker(utility::string_t symbol, int limit, utility::string_t lang, utility::string_t sec_type) {
        value obj = value::object(true);
        obj[P_SYMBOL] = value::string(symbol);
        obj[P_LIMIT] = limit;
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        if (!sec_type.empty()) {
            obj[P_SEC_TYPE] = value::string(sec_type);
        }
        return post(STOCK_BROKER, obj);
    }

    value QuoteClient::get_capital_flow(utility::string_t symbol, Market market, CapitalPeriod period,
                                        time_t begin_time, time_t end_time, int limit) {
        return get_capital_flow(symbol, enum_to_str(market), enum_to_str(period), begin_time, end_time, limit);
    }

    value QuoteClient::get_capital_flow(utility::string_t symbol, utility::string_t market, utility::string_t period,
                                        time_t begin_time, time_t end_time, int limit) {
        value obj = value::object(true);
        obj[P_SYMBOL] = value::string(symbol);
        obj[P_MARKET] = value::string(market);
        obj[P_PERIOD] = value::string(period);
        if (begin_time > 0) {
            obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
        }
        if (end_time > 0) {
            obj[P_END_TIME] = value::number(static_cast<int64_t>(end_time));
        }
        if (limit > 0) {
            obj[P_LIMIT] = limit;
        }
        return post(CAPITAL_FLOW, obj);
    }

    value QuoteClient::get_capital_distribution(utility::string_t symbol, Market market, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOL] = value::string(symbol);
        obj[P_MARKET] = value::string(enum_to_str(market));
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(CAPITAL_DISTRIBUTION, obj);
    }

    value QuoteClient::get_option_expiration(const value &symbols) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        return post(OPTION_EXPIRATION, obj);
    }

    value QuoteClient::get_option_chain(const utility::string_t symbol, time_t expiry, value option_filter,
                                        value return_greek_value) {
        value obj = value::object(true);
        value basic = value::object(true);
        basic[P_SYMBOL] = value::string(symbol);
        basic[P_EXPIRY] = value::number(static_cast<int64_t>(expiry));
        value option_basic = value::array();
        option_basic[0] = basic;
        obj[U("option_basic")] = option_basic;
        if (!option_filter.is_null()) {
            obj[U("option_filter")] = option_filter;
        }
        if (!return_greek_value.is_null()) {
            obj[U("return_greek_value")] = return_greek_value;
        }
        return post(OPTION_CHAIN, obj);
    }

    value QuoteClient::get_option_chain(const utility::string_t symbol, utility::string_t expiry, value option_filter,
                                        value return_greek_value, utility::string_t timezone) {
        time_t expiry_ts = Utils::date_string_to_timestamp(expiry, timezone);
        return get_option_chain(symbol, expiry_ts, option_filter, return_greek_value);
    }

    value QuoteClient::get_option_brief(const utility::string_t identifier) {
        value options = value::array();
        options[0] = value::string(identifier);
        return get_option_brief(options);
    }

    value QuoteClient::get_option_brief(value identifiers) {
        value options = identifiers_to_options(identifiers);
        return post(OPTION_BRIEF, options);
    }

    value QuoteClient::get_option_kline_value(value identifiers, time_t begin_time, time_t end_time) {
        return get_option_kline_value(identifiers, begin_time, end_time, U("day"), boost::none);
    }

    value QuoteClient::get_option_kline_value(value identifiers, time_t begin_time, time_t end_time,
                                             utility::string_t period, boost::optional<bool> with_hour_trading) {
        value options = value::array();
        for (size_t i = 0; i < identifiers.size(); ++i) {
            auto identifier = identifiers[i];
            utility::string_t symbol, expiry, right, strike;
            std::tie(symbol, expiry, right, strike) = ContractUtil::extract_option_info(identifier.as_string());
            if (symbol.empty() || expiry.empty() || right.empty()) {
                continue;
            }
            value obj = value::object(true);
            obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
            obj[P_END_TIME] = value::number(static_cast<int64_t>(end_time));
            obj[P_EXPIRY] = value::number(static_cast<int64_t>(Utils::date_string_to_timestamp(expiry)));
            obj[P_PERIOD] = value::string(period);
            if (with_hour_trading) {
                obj[P_WITH_HOUR_TRADING] = value::boolean(*with_hour_trading);
            }
            obj[P_RIGHT] = value::string(right);
            obj[P_STRIKE] = value::string(strike);
            obj[P_SYMBOL] = value::string(symbol);
            options[i] = obj;
        }
        return post(OPTION_KLINE, options);
    }

    vector<Kline> QuoteClient::get_option_kline(value identifiers, time_t begin_time, time_t end_time) {
        return get_option_kline(identifiers, begin_time, end_time, U("day"), boost::none);
    }

    vector<Kline> QuoteClient::get_option_kline(value identifiers, time_t begin_time, time_t end_time,
                                               utility::string_t period, boost::optional<bool> with_hour_trading) {
        value result = get_option_kline_value(identifiers, begin_time, end_time, period, with_hour_trading);
        json::array obj = result.as_array();
        vector<Kline> klines;
        for (const auto &bar: obj) {
            json::array items = bar.at(U("items")).as_array();
            vector<KlineItem> kline_items;
            for (const auto &item: items) {
                KlineItem kline_item;
                kline_item.from_json(item);
                kline_items.push_back(kline_item);
            }
            utility::string_t symbol = bar.at(U("symbol")).as_string();
            utility::string_t period = bar.at(U("period")).as_string();
            Kline kline;
            kline.symbol = symbol;
            kline.items = kline_items;
            kline.period = period;
            klines.push_back(kline);
        }

        return klines;
    }

    value QuoteClient::get_option_trade_tick(value identifiers) {
        value options = identifiers_to_options(identifiers);
        return post(OPTION_TRADE_TICK, options);
    }

    value QuoteClient::get_future_exchange(SecType sec_type) {
        value obj = value::object(true);
        obj[P_SEC_TYPE] = value::string(enum_to_str(sec_type));
        return post(FUTURE_EXCHANGE, obj);
    }

    value QuoteClient::get_future_contract_by_contract_code(utility::string_t contract_code) {
        value obj = value::object(true);
        obj[P_CONTRACT_CODE] = value::string(contract_code);
        return post(FUTURE_CONTRACT_BY_CONTRACT_CODE, obj);
    }

    value QuoteClient::get_future_contract_by_exchange_code(utility::string_t exchange_code) {
        value obj = value::object(true);
        obj[P_EXCHANGE_CODE] = value::string(exchange_code);
        return post(FUTURE_CONTRACT_BY_EXCHANGE_CODE, obj);
    }

    value QuoteClient::get_future_contracts(utility::string_t type) {
        value obj = value::object(true);
        obj[P_TYPE] = value::string(type);
        return post(FUTURE_CONTRACTS, obj);
    }

    value QuoteClient::get_future_continuous_contracts(utility::string_t type) {
        value obj = value::object(true);
        obj[P_TYPE] = value::string(type);
        return post(FUTURE_CONTINUOUS_CONTRACTS, obj);
    }

    value QuoteClient::get_future_current_contract(utility::string_t type) {
        value obj = value::object(true);
        obj[P_TYPE] = value::string(type);
        return post(FUTURE_CURRENT_CONTRACT, obj);
    }

    value
    QuoteClient::get_future_kline(value contract_codes, utility::string_t period, time_t begin_time, time_t end_time, int limit,
                                  utility::string_t page_token) {
        value obj = value::object(true);
        obj[P_CONTRACT_CODES] = contract_codes;
        obj[P_PERIOD] = value::string(period);
        obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
        obj[P_END_TIME] = value::number(static_cast<int64_t>(end_time));
        obj[P_LIMIT] = limit;
        obj[P_PAGE_TOKEN] = value::string(page_token);
        return post(FUTURE_KLINE, obj);
    }

    vector<Kline> QuoteClient::get_future_kline(value contract_codes, BarPeriod period, time_t begin_time,
                                                time_t end_time, int limit, utility::string_t page_token) {
        value result = get_future_kline(contract_codes, enum_to_str(period), begin_time, end_time, limit, page_token);
        json::array obj = result.as_array();
        vector<Kline> klines;
        for (const auto &bar: obj) {
            json::array items = bar.at(U("items")).as_array();
            vector<KlineItem> kline_items;
            for (const auto &item: items) {
                KlineItem kline_item;
                kline_item.from_json(item);
                kline_items.push_back(kline_item);
            }
            utility::string_t symbol = bar.at(U("contractCode")).as_string();
            Kline kline;
            kline.symbol = symbol;
            kline.contract_code = symbol;
            kline.items = kline_items;
            klines.push_back(kline);
        }
        return klines;
    }

    value QuoteClient::get_future_real_time_quote_value(value contract_codes) {
        value obj = value::object(true);
        obj[P_CONTRACT_CODES] = contract_codes;
        return post(FUTURE_REAL_TIME_QUOTE, obj);
    }

    vector<RealtimeQuote> QuoteClient::get_future_real_time_quote(value contract_codes) {
        value result = get_future_real_time_quote_value(contract_codes);
        json::array result_array = result.as_array();
        vector<RealtimeQuote> quotes;
        for (const auto &item: result_array) {
            RealtimeQuote realtime_quote;
            realtime_quote.from_json(item);
            quotes.push_back(realtime_quote);

        }
        return quotes;
    }


    value QuoteClient::get_future_tick(utility::string_t contract_code, long begin_index, long end_index, int limit) {
        value obj = value::object(true);
        obj[P_CONTRACT_CODE] = value::string(contract_code);
        obj[P_BEGIN_INDEX] = value::number(static_cast<int64_t>(begin_index));
        obj[P_END_INDEX] = value::number(static_cast<int64_t>(end_index));
        obj[P_LIMIT] = limit;
        return post(FUTURE_TICK, obj);
    }

    value QuoteClient::get_future_trading_date(utility::string_t contract_code, utility::string_t trading_date) {
        value obj = value::object(true);
        obj[P_CONTRACT_CODE] = value::string(contract_code);
        obj[P_TRADING_DATE] = value::string(trading_date);
        return post(FUTURE_TRADING_DATE, obj);
    }

    value QuoteClient::get_warrant_real_time_quote(const value &symbols) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        return post(WARRANT_REAL_TIME_QUOTE, obj)[P_ITEMS];
    }

    value QuoteClient::get_warrant_real_time_quote(const utility::string_t symbol) {
        value symbols = value::array();
        symbols[0] = value::string(symbol);
        return get_warrant_real_time_quote(symbols);
    }

    value QuoteClient::get_warrant_filter(const utility::string_t symbol, int page_size, int page,
                                          utility::string_t sort_field_name, utility::string_t sort_dir) {
        value obj = value::object(true);
        obj[P_SYMBOL] = value::string(symbol);
        if (page > 0) {
            obj[P_PAGE] = page;
        }
        if (page_size > 0) {
            obj[P_PAGE_SIZE] = page_size;
        }
        if (!sort_field_name.empty()) {
            obj[P_SORT_FIELD_NAME] = value::string(sort_field_name);
        }
        if (!sort_dir.empty()) {
            obj[P_SORT_DIR] = value::string(sort_dir);
        }
        return post(WARRANT_FILTER, obj)[P_ITEMS];
    }

    value QuoteClient::get_kline_quota(bool with_details) {
        value obj = value::object(true);
        obj[P_WITH_DETAILS] = with_details;
        return post(KLINE_QUOTA, obj);
    }

    value QuoteClient::get_addon_entitlements() {
        value obj = value::object(true);
        return post(ADDON_ENTITLEMENTS, obj);
    }

    // Option new interfaces

    value QuoteClient::get_option_symbols(utility::string_t market, utility::string_t lang) {
        value obj = value::object(true);
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(ALL_HK_OPTION_SYMBOLS, obj);
    }

    value QuoteClient::get_option_depth(const value &symbols, utility::string_t market) {
        value obj = value::object(true);
        // Callers pass an array of OCC identifier strings; server expects
        // `option_basic` to be an array of expanded contract objects
        // `[{symbol, expiry, right, strike}, ...]`. Match the Rust
        // `OptionDepthRequest` / Java `OptionCommonModel` wire shape.
        // If the caller already passes an array of objects, pass through.
        // NOTE: only the first element is checked for type. Heterogeneous arrays
        // (mixed strings and objects) are not supported: if symbols[0] is a string
        // the whole array is passed through identifiers_to_options, which skips
        // non-string elements; if symbols[0] is an object the array is passed
        // through as-is and string elements will be forwarded verbatim to the server.
        value option_basic = (symbols.is_array() && symbols.size() > 0 && symbols.at(0).is_string())
                                 ? identifiers_to_options(symbols)
                                 : symbols;
        obj[U("option_basic")] = option_basic;
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        return post(OPTION_DEPTH, obj);
    }

    value QuoteClient::get_option_timeline(const value &symbols, utility::string_t market, time_t begin_time) {
        value obj = value::object(true);
        // Match Rust `OptionTimelineRequest`: `option_query` is an array of
        // expanded contract objects, not raw identifier strings.
        value option_query = (symbols.is_array() && symbols.size() > 0 && symbols.at(0).is_string())
                                 ? identifiers_to_options(symbols)
                                 : symbols;
        obj[U("option_query")] = option_query;
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (begin_time > 0) {
            obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
        }
        return post(OPTION_TIMELINE, obj);
    }

    value QuoteClient::get_option_analysis(const value &symbols, utility::string_t market, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(OPTION_ANALYSIS, obj);
    }

    // Future new interfaces

    value QuoteClient::get_future_depth(value contract_codes, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_CONTRACT_CODES] = contract_codes;
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FUTURE_DEPTH, obj);
    }

    value QuoteClient::get_future_history_main_contract(value contract_codes, time_t begin_time, time_t end_time) {
        value obj = value::object(true);
        obj[P_CONTRACT_CODES] = contract_codes;
        if (begin_time > 0) {
            obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
        }
        if (end_time > 0) {
            obj[P_END_TIME] = value::number(static_cast<int64_t>(end_time));
        }
        return post(FUTURE_HISTORY_MAIN_CONTRACT, obj);
    }

    // Fund interfaces

    value QuoteClient::get_fund_symbols(utility::string_t lang) {
        value obj = value::object(true);
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FUND_ALL_SYMBOLS, obj);
    }

    value QuoteClient::get_fund_contracts(const value &symbols, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FUND_CONTRACTS, obj);
    }

    value QuoteClient::get_fund_quote(const value &symbols, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FUND_QUOTE, obj);
    }

    value QuoteClient::get_fund_history_quote(const value &symbols, time_t begin_time, time_t end_time, int limit, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (begin_time > 0) {
            obj[P_BEGIN_TIME] = value::number(static_cast<int64_t>(begin_time));
        }
        if (end_time > 0) {
            obj[P_END_TIME] = value::number(static_cast<int64_t>(end_time));
        }
        if (limit > 0) {
            obj[P_LIMIT] = limit;
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FUND_HISTORY_QUOTE, obj);
    }

    // Financial new interfaces

    value QuoteClient::get_corporate_action(const value &symbols, const utility::string_t &market,
                                            const utility::string_t &action_type, time_t begin_date,
                                            time_t end_date) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!action_type.empty()) {
            obj[P_ACTION_TYPE] = value::string(action_type);
        }
        // begin_date/end_date are epoch-ms int64. Java's Date field serializes to
        // epoch-ms via fastjson; Rust switched to Option<i64>. Omit when <= 0.
        if (begin_date > 0) {
            obj[P_BEGIN_DATE] = value::number(static_cast<int64_t>(begin_date));
        }
        if (end_date > 0) {
            obj[P_END_DATE] = value::number(static_cast<int64_t>(end_date));
        }
        return post(CORPORATE_ACTION, obj);
    }

    value QuoteClient::get_corporate_symbol_change(const value &symbols, const utility::string_t &market,
                                                   time_t begin_date, time_t end_date) {
        return get_corporate_action(symbols, market, U("symbol_change"), begin_date, end_date);
    }

    value QuoteClient::get_corporate_delisting(const value &symbols, const utility::string_t &market,
                                               time_t begin_date, time_t end_date) {
        return get_corporate_action(symbols, market, U("delisting"), begin_date, end_date);
    }

    value QuoteClient::get_corporate_ipo(const value &symbols, const utility::string_t &market,
                                         time_t begin_date, time_t end_date) {
        return get_corporate_action(symbols, market, U("ipo"), begin_date, end_date);
    }

    value QuoteClient::get_corporate_split(const value &symbols, const utility::string_t &market,
                                           time_t begin_date, time_t end_date) {
        return get_corporate_action(symbols, market, U("split"), begin_date, end_date);
    }

    value QuoteClient::get_corporate_dividend(const value &symbols, const utility::string_t &market,
                                              time_t begin_date, time_t end_date) {
        return get_corporate_action(symbols, market, U("dividend"), begin_date, end_date);
    }

    value QuoteClient::get_financial_daily(const value &symbols, utility::string_t market, const value &fields,
                                           utility::string_t begin_date, utility::string_t end_date,
                                           utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[P_MARKET] = value::string(market);
        obj[P_FIELDS] = fields;
        if (!begin_date.empty()) {
            obj[P_BEGIN_DATE] = value::string(begin_date);
        }
        if (!end_date.empty()) {
            obj[P_END_DATE] = value::string(end_date);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FINANCIAL_DAILY, obj);
    }

    value QuoteClient::get_financial_report(const value &symbols, utility::string_t market, const value &fields,
                                            utility::string_t period_type, time_t begin_date, time_t end_date,
                                            utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        obj[P_MARKET] = value::string(market);
        obj[P_FIELDS] = fields;
        obj[P_PERIOD_TYPE] = value::string(period_type);
        if (begin_date > 0) {
            obj[P_BEGIN_DATE] = value::number(static_cast<int64_t>(begin_date));
        }
        if (end_date > 0) {
            obj[P_END_DATE] = value::number(static_cast<int64_t>(end_date));
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FINANCIAL_REPORT, obj);
    }

    value QuoteClient::get_financial_report(const value &symbols, const value &fields,
                                            utility::string_t period_type, time_t begin_date, time_t end_date,
                                            utility::string_t lang) {
        return get_financial_report(symbols, U("US"), fields, period_type, begin_date, end_date, lang);
    }

    value QuoteClient::get_financial_currency(const value &symbols, utility::string_t market, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FINANCIAL_CURRENCY, obj);
    }

    value QuoteClient::get_financial_exchange_rate(const value &currency_list, utility::string_t begin_date, utility::string_t end_date,
                                                   utility::string_t timezone, utility::string_t lang) {
        value obj = value::object(true);
        obj[U("currency_list")] = currency_list;
        if (!begin_date.empty()) {
            obj[P_BEGIN_DATE] = value::string(begin_date);
        }
        if (!end_date.empty()) {
            obj[P_END_DATE] = value::string(end_date);
        }
        if (!timezone.empty()) {
            obj[U("timezone")] = value::string(timezone);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(FINANCIAL_EXCHANGE_RATE, obj);
    }

    // Other quote new interfaces

    value QuoteClient::get_stock_fundamental(const value &symbols, utility::string_t market, utility::string_t sec_type, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!sec_type.empty()) {
            obj[P_SEC_TYPE] = value::string(sec_type);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(STOCK_FUNDAMENTAL, obj);
    }

    value QuoteClient::get_trade_rank(utility::string_t market, utility::string_t lang) {
        value obj = value::object(true);
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(TRADE_RANK, obj);
    }

    value QuoteClient::get_quote_overnight(const value &symbols, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOLS] = symbols;
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(QUOTE_OVERNIGHT, obj);
    }

    value QuoteClient::get_broker_hold(utility::string_t market, utility::string_t order_by, utility::string_t direction,
                                       int limit, int page, utility::string_t lang) {
        value obj = value::object(true);
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!order_by.empty()) {
            obj[U("order_by")] = value::string(order_by);
        }
        if (!direction.empty()) {
            obj[U("direction")] = value::string(direction);
        }
        if (limit > 0) {
            obj[P_LIMIT] = limit;
        }
        if (page > 0) {
            obj[P_PAGE] = page;
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(BROKER_HOLD, obj);
    }

    value QuoteClient::get_market_scanner_tags(utility::string_t market, const value &multi_tags_fields) {
        value obj = value::object(true);
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!multi_tags_fields.is_null()) {
            obj[U("multi_tag_field_list")] = multi_tags_fields;
        }
        return post(MARKET_SCANNER_TAGS, obj);
    }

    value QuoteClient::get_market_scanner(utility::string_t market) {
        // Minimal server-accepted payload matching Java MarketScannerModel: market + page/page_size.
        // Scanner filters are optional; callers wanting rich filter support can invoke the
        // underlying endpoint directly. This overload is convenience-only.
        value obj = value::object(true);
        obj[P_MARKET] = value::string(market.empty() ? U("US") : market);
        obj[P_PAGE] = value::number(1);
        obj[P_PAGE_SIZE] = value::number(20);
        return post(MARKET_SCANNER, obj);
    }

    // Industry related interfaces

    value QuoteClient::get_industry_list(utility::string_t industry_level, utility::string_t lang) {
        value obj = value::object(true);
        if (!industry_level.empty()) {
            obj[U("industry_level")] = value::string(industry_level);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(INDUSTRY_LIST, obj);
    }

    value QuoteClient::get_industry_stocks(utility::string_t industry_id, utility::string_t market, utility::string_t lang) {
        value obj = value::object(true);
        obj[U("industry_id")] = value::string(industry_id);
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(INDUSTRY_STOCKS, obj);
    }

    value QuoteClient::get_stock_industry(utility::string_t symbol, utility::string_t market, utility::string_t sec_type, utility::string_t lang) {
        value obj = value::object(true);
        obj[P_SYMBOL] = value::string(symbol);
        if (!market.empty()) {
            obj[P_MARKET] = value::string(market);
        }
        if (!sec_type.empty()) {
            obj[P_SEC_TYPE] = value::string(sec_type);
        }
        if (!lang.empty()) {
            obj[P_LANG] = value::string(lang);
        }
        return post(STOCK_INDUSTRY, obj);
    }


}
