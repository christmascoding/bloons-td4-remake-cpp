package bloonstd4_fla
{
   import flash.accessibility.*;
   import flash.display.*;
   import flash.errors.*;
   import flash.events.*;
   import flash.external.*;
   import flash.filters.*;
   import flash.geom.*;
   import flash.media.*;
   import flash.net.*;
   import flash.system.*;
   import flash.text.*;
   import flash.text.ime.*;
   import flash.ui.*;
   import flash.utils.*;
   
   [Embed(source="/_assets/assets.swf", symbol="symbol2072")]
   public dynamic class toweroptions_446 extends MovieClip
   {
      
      public var targpriority:MovieClip;
      
      public var sellTowerBtn:MovieClip;
      
      public var towername_txt:TextField;
      
      public var upgrade_group:MovieClip;
      
      public var towerlevel_txt:TextField;
      
      public var popcount_mc:MovieClip;
      
      public function toweroptions_446()
      {
         super();
         addFrameScript(0,this.frame1);
      }
      
      public function Refresh() : *
      {
         if(!parent.currentTower)
         {
            return;
         }
         var _loc1_:int = 1;
         while(_loc1_ < 5)
         {
            this.upgrade_group["upgrade" + _loc1_].upgrade = parent.currentTower.type + "" + _loc1_;
            this.upgrade_group["upgrade" + _loc1_].gotoAndStop(parent.currentTower.type + "" + _loc1_);
            if(parent.currentTower.upgradeNum >= _loc1_)
            {
               this.upgrade_group["upgrade" + _loc1_].hasbought.visible = true;
               this.upgrade_group["upgrade" + _loc1_].cost_txt.visible = false;
            }
            else
            {
               this.upgrade_group["upgrade" + _loc1_].hasbought.visible = false;
               this.upgrade_group["upgrade" + _loc1_].cost_txt.visible = true;
               this.upgrade_group["upgrade" + _loc1_].cost_txt.text = parent.GetUpgradeCost(_loc1_);
               this.upgrade_group["upgrade" + _loc1_].CheckAfford();
            }
            _loc1_++;
         }
         this.upgrade_group.upgrade4lock.visible = true;
         this.upgrade_group.upgrade4lock.minrank_txt.text = parent.currentTower.ug4_unlock_order.toString();
         this.upgrade_group.upgrade4lock.addEventListener(MouseEvent.CLICK,this.buymaxrankClick);
         this.upgrade_group.upgrade4lock.buttonMode = true;
         if(parent.userProfile.data.towerUnlocks[parent.currentTower.ug4_unlock_order - 1] == 1)
         {
            this.upgrade_group.upgrade4lock.visible = false;
         }
         if(parent.currentTower.type == "beacon" && parent.currentTower.upgradeNum == 4)
         {
            this.upgrade_group.monkeystormbtn.visible = true;
         }
         else
         {
            this.upgrade_group.monkeystormbtn.visible = false;
         }
      }
      
      public function sellTower(param1:MouseEvent) : *
      {
         parent.SellCurrentTower();
      }
      
      public function sellTowerOver(param1:MouseEvent) : *
      {
         this.sellTowerBtn.gotoAndStop(2);
      }
      
      public function sellTowerOut(param1:MouseEvent) : *
      {
         this.sellTowerBtn.gotoAndStop(1);
      }
      
      public function buymaxrankClick(param1:Event) : *
      {
         parent.showItemStore("maxrank");
      }
      
      internal function frame1() : *
      {
         this.upgrade_group.upgrade1.upgrade = "na";
         this.upgrade_group.upgrade2.upgrade = "na";
         this.upgrade_group.upgrade3.upgrade = "na";
         this.upgrade_group.upgrade4.upgrade = "na";
         this.sellTowerBtn.addEventListener(MouseEvent.MOUSE_DOWN,this.sellTower);
         this.sellTowerBtn.addEventListener(MouseEvent.ROLL_OVER,this.sellTowerOver);
         this.sellTowerBtn.addEventListener(MouseEvent.ROLL_OUT,this.sellTowerOut);
      }
   }
}

