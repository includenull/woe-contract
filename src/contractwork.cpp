#include <eosio/eosio.hpp>
#include <eosio/print.hpp>
#include <eosio/singleton.hpp>
#include <eosio/asset.hpp>
#include <eosio/system.hpp>
#include <eosio/symbol.hpp>
#include <string>
#include <eosio/crypto.hpp>
#include <eosio/action.hpp>
#include <eosio/transaction.hpp>

#include <safecast.hpp>

using namespace std;
using namespace eosio;

class [[eosio::contract("contractwork")]] contractwork : public eosio::contract {

public:
    using contract::contract;

    struct pair_schema {
        string      pair_id;
        string      src;
    };

    struct token_t{
      name contract;
      symbol symbol;
    };

    struct currSlot_t {
        uint128_t sqrtPriceX64;
        int32_t tick;
        uint32_t lastObservationTimestamp;
        uint32_t currentObservationNum;
        uint32_t maxObservationNum;
    };

    struct memo_schema {
        string                  action;
        uint64_t                min_return;
        symbol_code             ticker_return;
        name                    contract_return;
        vector<pair_schema>     pair_ids;
    };

    struct alcorpairs {
		uint64_t id;
		bool    active;
        extended_asset tokenA;
        extended_asset tokenB;
        int32_t fee;
        uint8_t feeProtocol;
        int32_t tickSpacing;
        uint64_t maxLiquidityPerTick;
        currSlot_t currSlot;
        uint128_t feeGrowthGlobalAX64;
        uint128_t feeGrowthGlobalBX64;
        asset protocolFeeA;
        asset protocolFeeB;
        uint64_t liquidity;
		uint64_t primary_key() const { return id; }
	};
    typedef eosio::multi_index<"pools"_n, alcorpairs> alcor_pairs_t;

    struct adexpairs {
        uint64_t        id;
        symbol_code     code;
        extended_asset  base_token;
        extended_asset  quote_token;
        asset           pool_fee;
        asset           platform_fee;
        block_timestamp created_at;
        block_timestamp updated_at;

        uint64_t primary_key() const { return id; }
    };
    typedef eosio::multi_index<"pools"_n, adexpairs> adex_pairs_t;

    // Define a struct for the "market" table
    struct alcormarkets {
        uint64_t id;
        extended_symbol base_token;
        extended_symbol quote_token;
        asset min_buy;
        asset min_sell;
        bool frozen;
        uint8_t fee;

        uint64_t primary_key() const { return id; }
    };
    typedef multi_index<"markets"_n, alcormarkets> alcordex_markets_t;

    struct tacopairs {
		symbol_code id;
		asset    supply;
        extended_asset pool1;
        extended_asset pool2;
		uint64_t primary_key() const { return id.raw(); }
	};
    typedef eosio::multi_index<"pairs"_n, tacopairs> taco_pairs_t;

    struct defiboxpairs {
		uint64_t id;
		token_t    token0;
        token_t    token1;
        asset   reserve0;
        asset   reserve1;
        uint64_t liquidity_token;
        double price0_last;
        double price1_last;
        uint64_t price0_cumulative_last;
        uint64_t price1_cumulative_last;
        time_point_sec  block_time_last;

		uint64_t primary_key() const { return id; }
	};
    typedef eosio::multi_index<"pairs"_n, defiboxpairs> defibox_pairs_t;

    struct neftypairs {
        symbol_code code;
        bool active;
        extended_asset reserve0;
        extended_asset reserve1;
        uint64_t total_liquidity;
        block_timestamp created_time;
        block_timestamp updated_time;
        uint64_t primary_key() const { return code.raw(); }
    };
    typedef eosio::multi_index<"pairs"_n, neftypairs> nefty_pairs_t;
    
    struct accounts_s {
      asset    balance;

      uint64_t primary_key()const { return balance.symbol.code().raw(); }
    };
    typedef eosio::multi_index< "accounts"_n, accounts_s > accounts_t;

    struct wfglobal {
      eosio::asset                swax_currently_earning;
      eosio::asset                swax_currently_backing_lswax;
      eosio::asset                liquified_swax;
      eosio::asset                revenue_awaiting_distribution;
      eosio::asset                total_revenue_distributed;
      eosio::asset                wax_for_redemption;
      uint64_t                    last_epoch_start_time;
      eosio::asset                wax_available_for_rentals;
      eosio::asset                cost_to_rent_1_wax;
      eosio::name                 current_cpu_contract;
      uint64_t                    next_stakeall_time;
      uint64_t                    last_incentive_distribution;
      eosio::asset                incentives_bucket;
      eosio::asset                total_value_locked;
      uint64_t                    total_shares_allocated;
      uint64_t                    last_compound_time;
      eosio::asset                minimum_stake_amount;
      eosio::asset                minimum_unliquify_amount;
      uint64_t                    initial_epoch_start_time;
      uint64_t                    cpu_rental_epoch_length_seconds;
      uint64_t                    seconds_between_epochs;
      uint64_t                    user_share_1e6;
      uint64_t                    pol_share_1e6;
      uint64_t                    ecosystem_share_1e6;
      std::vector<eosio::name>    admin_wallets;
      std::vector<eosio::name>    cpu_contracts;
      uint64_t                    redemption_period_length_seconds;
      uint64_t                    seconds_between_stakeall;
      eosio::name                 fallback_cpu_receiver;
      uint64_t                    protocol_fee_1e6;
      eosio::asset                total_rewards_claimed;

      EOSLIB_SERIALIZE(wfglobal, (swax_currently_earning)
        (swax_currently_backing_lswax)
        (liquified_swax)
        (revenue_awaiting_distribution)
        (total_revenue_distributed)
        (wax_for_redemption)
        (last_epoch_start_time)
        (wax_available_for_rentals)
        (cost_to_rent_1_wax)
        (current_cpu_contract)
        (next_stakeall_time)
        (last_incentive_distribution)
        (incentives_bucket)
        (total_value_locked)
        (total_shares_allocated)
        (last_compound_time)
        (minimum_stake_amount)
        (minimum_unliquify_amount)
        (initial_epoch_start_time)
        (cpu_rental_epoch_length_seconds)
        (seconds_between_epochs)
        (user_share_1e6)
        (pol_share_1e6)
        (ecosystem_share_1e6)
        (admin_wallets)
        (cpu_contracts)
        (redemption_period_length_seconds)
        (seconds_between_stakeall)
        (fallback_cpu_receiver)
        (protocol_fee_1e6)
        (total_rewards_claimed)
      )
    };
    using waxfusion_global_singleton = eosio::singleton<"global"_n, wfglobal>;

    [[eosio::on_notify("*::transfer")]]
    void on_transfer(name from, name to, eosio::asset quantity, string memo)
    {
        // ignore dex contract accounts
        set<eosio::name> discards = {
            "swap.alcor"_n,
            "swap.taco"_n,
            "swap.box"_n,
            "swap.adex"_n,
            "swap.nefty"_n,
            "alcordexmain"_n,
            "token.fusion"_n,
            "dapp.fusion"_n,
            get_self()
        };
        if(discards.find(from) != discards.end())
            return;

        check(to == get_self(), get_self().to_string()+" error: Wrong dest");
        check(quantity.amount > 0, get_self().to_string()+" error: Insufficient value");
        check(memo.length() > 0, get_self().to_string()+" error: Memo is empty");

        require_auth(from);      

        const memo_schema parsed_memo = parse_memo(memo);

        if(parsed_memo.action == "swap") {
            /*check(
                is_account_open(
                    extended_symbol(symbol(parsed_memo.ticker_return, 0), parsed_memo.contract_return),
                    from
                ),
                from.to_string()+" needs to open account for token "+parsed_memo.ticker_return.to_string()+"@"+parsed_memo.contract_return.to_string()
            );*/
            startSwapChain(
                from,
                extended_asset(quantity, get_first_receiver()),
                parsed_memo.min_return,
                parsed_memo.ticker_return,
                parsed_memo.contract_return,
                parsed_memo.pair_ids
            );
        }
        else
            check(false, get_self().to_string()+" error: Invalid action in memo");
    }

    bool is_digit( const string str )
    {
        if ( !str.size() ) return false;
        for ( const auto c: str ) {
            if ( !isdigit(c) ) return false;
        }
        return true;
    }

    vector<string> split( const string str, const string delim )
    {
        vector<string> splits;
        if ( str.size() == 0 ) return splits;

        size_t prev = 0, pos = 0;
        do
        {
            pos = str.find(delim, prev);
            if (pos == std::string::npos) pos = str.length();
            string split = str.substr(prev, pos-prev);
            if (split.length() > 0) splits.push_back(split);
            prev = pos + delim.length();
        }
        while (pos < str.length() && prev < str.length());
        return splits;
    }

    asset get_balance(extended_symbol token, const name& owner)
    {
      accounts_t accountstable( token.get_contract(), owner.value );
      auto account_itr = accountstable.find( token.get_symbol().code().raw() ); 
      if(account_itr == accountstable.end())
        return asset{ 0, token.get_symbol() };

      const auto& ac = accountstable.get( token.get_symbol().code().raw() );
      return ac.balance;
    }

    bool is_account_open(extended_symbol token, const name& owner)
    {
      accounts_t accountstable( token.get_contract(), owner.value );
      auto account_itr = accountstable.find( token.get_symbol().code().raw() ); 
      if(account_itr == accountstable.end())
        return false;

      return true;
    }

    /****
    Sources: @d = defibox, @a2 = alcor v2, @t = taco, @n = neftyblocks
     Swap: swap,<min_return>,<SYMBOL>@<contract>|<PAIRID>@<src>-<PAIRID>@<src>
        ie swap,10000000,WAX@eosio.token|SHITAC@t-29@a-291@d
    ***/
    memo_schema parse_memo(const string memo) {
        memo_schema result;

        // Get the action
        const string delimiterA = ",";
        const uint64_t iDelimiterA = memo.find(delimiterA);
        check(iDelimiterA != string::npos, get_self().to_string()+" error: Action is required");
        result.action = memo.substr(0, iDelimiterA);

        // Get min_return
        const string delimiterMinReturn = ",";
        const uint64_t iDelimiterMinReturn = memo.find(delimiterMinReturn, iDelimiterA+1);
        check(iDelimiterMinReturn != std::string::npos, get_self().to_string()+" error: Min return is required");
        const string min_return_string = memo.substr(iDelimiterA+1, iDelimiterMinReturn - (iDelimiterA + 1));
        check(is_digit(min_return_string), get_self().to_string()+" error: Min return "+min_return_string+" invalid format");
        result.min_return = std::stoll(min_return_string);

        // Get ticker
        const string delimiterTicker = "@";
        const uint64_t iDelimiterTicker = memo.find(delimiterTicker, iDelimiterMinReturn + 1);
        check(iDelimiterTicker != std::string::npos, get_self().to_string()+" error: Ticker is required");
        result.ticker_return = symbol_code(memo.substr(iDelimiterMinReturn + 1, iDelimiterTicker - (iDelimiterMinReturn + 1)));

        //Get contract
        const string delimiterContract = "|";
        const uint64_t iDelimiterContract = memo.find(delimiterContract, iDelimiterTicker + 1);
        check(iDelimiterContract != std::string::npos, get_self().to_string()+" error: Contract is required");
        result.contract_return = name(memo.substr(iDelimiterTicker + 1, iDelimiterContract - (iDelimiterTicker + 1)));

        // Get route
        const vector<string> path = split(memo.substr(iDelimiterContract+1, memo.length()), "-");
        check(path.size(), get_self().to_string()+" error: No pair provided for routing");

        result.pair_ids = vector<pair_schema> {};

        for(auto itr = path.begin(); itr != path.end(); ++itr) {
            pair_schema pair;
            const vector<string> splitvector = split(*itr, "@");
            pair.pair_id = splitvector[0];
            pair.src = splitvector[1];
            result.pair_ids.push_back(pair);
        }

        return result;
    }

    struct pool_schema {
        string src;
        string pair_id;
        extended_asset pool1;
        extended_asset pool2;
    };

    pool_schema fetchPool(const string src, const string pair_id) {
        pool_schema pool;
        pool.src = src;
        pool.pair_id = pair_id;

        if(src == "a2") {
            check(is_digit(pair_id), get_self().to_string()+" error: Alcor pool "+pair_id+" invalid format");

            alcor_pairs_t pairs_table("swap.alcor"_n, name("swap.alcor").value);
            auto pairs_itr = pairs_table.find(std::stoll(pair_id));
            check(pairs_itr != pairs_table.end(), get_self().to_string()+" error: Alcor pool "+pair_id+" not found");
            
            pool.pool1 = pairs_itr->tokenA;
            pool.pool2 = pairs_itr->tokenB;

            return pool;
        }
        else if(src == "ad") {
            check(is_digit(pair_id), get_self().to_string()+" error: Alcor market "+pair_id+" invalid format");

            alcordex_markets_t markets_table("alcordexmain"_n, name("alcordexmain").value);
            auto markets_itr = markets_table.find(std::stoll(pair_id));
            check(markets_itr != markets_table.end(), get_self().to_string()+" error: Alcor market "+pair_id+" not found");

            pool.pool1 = extended_asset(asset(0, markets_itr->base_token.get_symbol()), markets_itr->base_token.get_contract());
            pool.pool2 = extended_asset(asset(0, markets_itr->quote_token.get_symbol()), markets_itr->quote_token.get_contract());

            return pool;
        }
        else if(src == "d") {
            check(is_digit(pair_id), get_self().to_string()+" error: Defibox pool "+pair_id+" invalid format");

            defibox_pairs_t pairs_table("swap.box"_n, name("swap.box").value);
            auto pairs_itr = pairs_table.find(std::stoll(pair_id));
            check(pairs_itr != pairs_table.end(), get_self().to_string()+" error: Defibox pool "+pair_id+" not found");

            pool.pool1 = extended_asset(pairs_itr->reserve0, pairs_itr->token0.contract);
            pool.pool2 = extended_asset(pairs_itr->reserve1, pairs_itr->token1.contract);

            return pool;
        }
        else if(src == "t") {
            taco_pairs_t pairs_table("swap.taco"_n, name("swap.taco").value);
            auto pairs_itr = pairs_table.find(symbol_code(pair_id).raw());
            check(pairs_itr != pairs_table.end(), get_self().to_string()+" error: Taco pool "+pair_id+" not found");
            
            pool.pool1 = pairs_itr->pool1;
            pool.pool2 = pairs_itr->pool2;

            return pool;
        }
        else if(src == "a") {
            adex_pairs_t pairs_table("swap.adex"_n, name("swap.adex").value);
            auto pairs_itr = pairs_table.find(std::stoll(pair_id));
            check(pairs_itr != pairs_table.end(), get_self().to_string()+" error: Adex pool "+pair_id+" not found");

            pool.pool1 = pairs_itr->base_token;
            pool.pool2 = pairs_itr->quote_token;

            return pool;
        }
        else if(src == "n") {
            nefty_pairs_t pairs_table("swap.nefty"_n, name("swap.nefty").value);
            auto pairs_itr = pairs_table.find(symbol_code(pair_id).raw());
            check(pairs_itr != pairs_table.end(), get_self().to_string()+" error: NeftyBlocks pool "+pair_id+" not found");

            pool.pool1 = pairs_itr->reserve0;
            pool.pool2 = pairs_itr->reserve1;

            return pool;
        }
        else if(src == "wf") {
          pool.pool1 = extended_asset(asset(0, symbol("WAX", 8)), "eosio.token"_n);
          pool.pool2 = extended_asset(asset(0, symbol("LSWAX", 8)), "token.fusion"_n);

          return pool;
        }
        else
            check(false, get_self().to_string()+" error: Pool src "+src+" not supported");
    }

    void processSwap(extended_asset send, extended_symbol receive, pool_schema pool) {
        name exchange_account;
        string memo;

        string buyMemoAmount = "0.";
            if(receive.get_symbol().precision() < 1)
                buyMemoAmount = "0";
            else
                for(int i = 0; i < receive.get_symbol().precision(); ++i)
                    buyMemoAmount += "0";
        if(pool.src == "a2") {
            exchange_account = "swap.alcor"_n;
            // swapexactin#2#myaccount#1.0013 USDT@tethertether#0
            memo = "swapexactin#"+pool.pair_id+"#"+get_self().to_string()+'#'+buyMemoAmount+" "+receive.get_symbol().code().to_string()+"@"+receive.get_contract().to_string()+"#0";
        }
        else if(pool.src == "ad") {
            exchange_account = "alcordexmain"_n;
            memo = buyMemoAmount+" "+receive.get_symbol().code().to_string()+"@"+receive.get_contract().to_string();
        }
        else if(pool.src == "d") {
            exchange_account = "swap.box"_n;
            memo = "swap,0,"+pool.pair_id;
        }
        else if(pool.src == "t") {
            exchange_account = "swap.taco"_n;
            memo = buyMemoAmount+" "+receive.get_symbol().code().to_string()+"@"+receive.get_contract().to_string();
        }
        else if(pool.src == "a") {
            exchange_account = "swap.adex"_n;
            memo = "swap:"+pool.pair_id+";";
        }
        else if(pool.src == "n") {
            exchange_account = "swap.nefty"_n;
            memo = "swap:"+pool.pair_id;
        }
        else
            check(false, get_self().to_string()+" error: Pool src "+pool.src+" not supported");

        action(
            permission_level(get_self(), "active"_n),
            send.contract,
            "transfer"_n,
            std::make_tuple(
                get_self(),
                exchange_account,
                send.quantity,
                memo
            )
        ).send();
    }

    void processLiquidStaking(extended_asset send, extended_symbol receive, pool_schema pool) {
      if(pool.src == "wf") {
        waxfusion_global_singleton _waxfusion_global("dapp.fusion"_n, name("dapp.fusion").value);
        wfglobal waxfusion_global;
        waxfusion_global = _waxfusion_global.get();
  
        // Staking WAX to LSWAX
        if(send.quantity.symbol.code().to_string() == "WAX" && send.contract == "eosio.token"_n) {
          action(
            permission_level(get_self(), "active"_n),
            "dapp.fusion"_n,
            "stake"_n,
            std::make_tuple(
              get_self()
            )
          ).send();
          action(
            permission_level(get_self(), "active"_n),
            send.contract,
            "transfer"_n,
            std::make_tuple(
              get_self(),
              "dapp.fusion"_n,
              send.quantity,
              string("stake")
            )
          ).send();
          action(
            permission_level(get_self(), "active"_n),
            "dapp.fusion"_n,
            "liquifyexact"_n,
            std::make_tuple(
              get_self(),
              asset(send.quantity.amount, symbol("SWAX", 8)),
              asset(
                mulDiv(
                  uint64_t(waxfusion_global.liquified_swax.amount),
                  uint64_t(send.quantity.amount),
                  uint128_t(waxfusion_global.swax_currently_backing_lswax.amount)
                ),
                symbol("LSWAX", 8)
              )
            )
          ).send();
        }
        else {
          // unstaking LSWAX to WAX
          action(
            permission_level(get_self(), "active"_n),
            "dapp.fusion"_n,
            "stake"_n,
            std::make_tuple(
              get_self()
            )
          ).send();
          action(
            permission_level(get_self(), "active"_n),
            send.contract,
            "transfer"_n,
            std::make_tuple(
              get_self(),
              "dapp.fusion"_n,
              send.quantity,
              string(
                "|unliquify_exact|"+to_string(mulDiv(
                  uint64_t(waxfusion_global.swax_currently_backing_lswax.amount),
                  uint64_t(send.quantity.amount),
                  uint128_t(waxfusion_global.liquified_swax.amount)
                ))+"|"
              )
            )
          ).send();
          action(
            permission_level(get_self(), "active"_n),
            "dapp.fusion"_n,
            "instaredeem"_n,
            std::make_tuple(
              get_self(),
              asset(
                mulDiv(
                  uint64_t(waxfusion_global.swax_currently_backing_lswax.amount),
                  uint64_t(send.quantity.amount),
                  uint128_t(waxfusion_global.liquified_swax.amount)
                ),
                symbol("SWAX", 8)
              )
            )
          ).send();
        }
      } // if pool.src == "wf"
      else
        check(false, get_self().to_string()+" error: Liquid staking pool src "+pool.src+" not supported");
    }

    extended_symbol getExSymbOutOfPool(extended_asset send, pool_schema pool) {
        if(pool.pool1.contract == send.contract && pool.pool1.quantity.symbol.code() == send.quantity.symbol.code())
            return extended_symbol( pool.pool2.quantity.symbol, pool.pool2.contract );
        else if(pool.pool2.contract == send.contract && pool.pool2.quantity.symbol.code() == send.quantity.symbol.code())
            return extended_symbol( pool.pool1.quantity.symbol, pool.pool1.contract );
        else
            check(false, get_self().to_string()+" error: Sent "+send.quantity.symbol.code().to_string()+"@"+send.contract.to_string()+" is not in pool id "+pool.pair_id+" from "+pool.src);
    }

    [[eosio::action]]
    void runstep(name original_from, uint64_t min_return, symbol_code ticker_return, name contract_return, int32_t fee, extended_asset send_balance_difference, extended_asset previous_bal, vector<pair_schema> pair_ids) {
        require_auth(get_self());

        if(pair_ids.size()) {
            pair_schema pair_id = pair_ids.front();
            // get pool
            pool_schema pool = fetchPool(pair_id.src, pair_id.pair_id);
            extended_symbol receive;

            // Process refund if there was one from previous send (mainly alcordexmain)
            asset send_balance_after_send = get_balance(
                extended_symbol(send_balance_difference.quantity.symbol, send_balance_difference.contract),
                get_self()
            );
            // If there is still balance then it means a refund occured
            if((send_balance_after_send.amount - send_balance_difference.quantity.amount) > 0) {
                // then transfer refund to original from
                action(
                    permission_level(get_self(), "active"_n),
                    send_balance_difference.contract,
                    "transfer"_n,
                    std::make_tuple(
                        get_self(),
                        original_from,
                        asset((send_balance_after_send.amount - send_balance_difference.quantity.amount), send_balance_difference.quantity.symbol),
                        string("WaxOnEdge refund excess balance")
                    )
                ).send();
            }

            // Process step
            extended_asset send_balance_before_send = extended_asset(get_balance(
                extended_symbol(previous_bal.quantity.symbol, previous_bal.contract),
                get_self()
            ), previous_bal.contract);
            extended_asset to_send(asset(send_balance_before_send.quantity.amount - previous_bal.quantity.amount, previous_bal.quantity.symbol), previous_bal.contract);
            receive = getExSymbOutOfPool(to_send, pool);

            if(pool.src == "wf")
              processLiquidStaking(to_send, receive, pool);
            else
              processSwap(to_send, receive, pool);

            // Process new send_balance_difference
            extended_asset send_balance_difference = extended_asset(
                asset(send_balance_before_send.quantity.amount - to_send.quantity.amount, send_balance_before_send.quantity.symbol),
                send_balance_before_send.contract
            );

            pair_ids.erase(pair_ids.begin());

            action(
                permission_level(get_self(), "active"_n),
                get_self(),
                "runstep"_n,
                std::make_tuple(
                    original_from,
                    min_return,
                    ticker_return,
                    contract_return,
                    fee,
                    send_balance_difference,
                    extended_asset(get_balance(receive, get_self()), receive.get_contract()),
                    pair_ids
                )
            ).send();
        }
        else {
            // Process refund if there was one from previous send (mainly alcordexmain)
            asset send_balance_after_send = get_balance(
                extended_symbol(send_balance_difference.quantity.symbol, send_balance_difference.contract),
                get_self()
            );
            // If there is still balance then it means a refund occured
            if((send_balance_after_send.amount - send_balance_difference.quantity.amount) > 0) {
                // then transfer refund to original from
                action(
                    permission_level(get_self(), "active"_n),
                    send_balance_difference.contract,
                    "transfer"_n,
                    std::make_tuple(
                        get_self(),
                        original_from,
                        asset((send_balance_after_send.amount - send_balance_difference.quantity.amount), send_balance_difference.quantity.symbol),
                        string("WaxOnEdge refund excess balance")
                    )
                ).send();
            }

            // To check return condition and send back to original from
            const name feeWallet("piggybank.we");

            asset send_balance_current = get_balance(
                extended_symbol(previous_bal.quantity.symbol, previous_bal.contract),
                get_self()
            );
            extended_asset to_send(asset(send_balance_current.amount - previous_bal.quantity.amount, previous_bal.quantity.symbol), previous_bal.contract);

            check(
                to_send.quantity.symbol.code() == ticker_return,
                get_self().to_string()+" error: Returned token symbol code "+to_send.quantity.symbol.code().to_string()+" is not equal to "+ticker_return.to_string()
            );
            check(
                to_send.contract == contract_return,
                get_self().to_string()+" error: Returned token contract "+to_send.contract.to_string()+" is not equal to "+contract_return.to_string()
            );
            const extended_asset protocol_fee = {to_send.quantity.amount * fee / 10000, to_send.get_extended_symbol()};
            to_send.quantity.amount = to_send.quantity.amount - protocol_fee.quantity.amount;
           
            check(
                to_send.quantity.amount >= min_return,
                get_self().to_string()+" error: Returned amount "+to_string(to_send.quantity.amount)+" is not greater or equal than "+to_string(min_return)
            );

            action(
                permission_level(get_self(), "active"_n),
                to_send.contract,
                "transfer"_n,
                std::make_tuple(
                    get_self(),
                    original_from,
                    to_send.quantity,
                    string("WaxOnEdge swap")
                )
            ).send();
            if(protocol_fee.quantity.amount > 0) {
                action(
                    permission_level(get_self(), "active"_n),
                    protocol_fee.contract,
                    "transfer"_n,
                    std::make_tuple(
                        get_self(),
                        feeWallet,
                        protocol_fee.quantity,
                        string("WaxOnEdge fees oink oink")
                    )
                ).send();
            }
        }
    }

    [[eosio::action]]
    void madeonwoe() {
        // This is a no-op action, it does nothing.
    }

    void startSwapChain(name from, extended_asset first_send, uint64_t min_return, symbol_code ticker_return, name contract_return, vector<pair_schema> pair_ids) {       
        int32_t fee = 30;
        pair_schema pair_id = pair_ids.front();

        // Set fee to 0 if there is only a market route
        if(pair_ids.size() == 1)
            if(pair_id.src == "ad")
                fee = 0;


        pool_schema pool = fetchPool(pair_id.src, pair_id.pair_id);
        extended_symbol receive = getExSymbOutOfPool(first_send, pool);
        extended_asset send_balance_before_send = extended_asset(get_balance(
            extended_symbol(first_send.quantity.symbol, first_send.contract),
            get_self()
        ), first_send.contract);

        if(pool.src == "wf")
          processLiquidStaking(first_send, receive, pool);
        else
          processSwap(first_send, receive, pool);

        extended_asset send_balance_difference = extended_asset(
            asset(send_balance_before_send.quantity.amount - first_send.quantity.amount, send_balance_before_send.quantity.symbol),
            send_balance_before_send.contract
        );

        pair_ids.erase(pair_ids.begin());

        action(
            permission_level(get_self(), "active"_n),
            get_self(),
            "runstep"_n,
            std::make_tuple(
                from,
                min_return,
                ticker_return,
                contract_return,
                fee,
                send_balance_difference,
                extended_asset(get_balance(receive, get_self()), receive.get_contract()),
                pair_ids
            )
        ).send();
    }

    // https://github.com/mdcryptonfts/waxfusion/blob/main/dapp.fusion/contracts/safe.cpp#L4
    int64_t mulDiv( uint64_t a, uint64_t b, uint128_t denominator ) {
      uint128_t prod = safecast::mul(uint128_t(a), uint128_t(b));
      uint128_t result = safecast::div(prod, denominator);

      return safecast::safe_cast<int64_t>(result);
    }

// end of public

/**    ***/

private:


// end of private


};